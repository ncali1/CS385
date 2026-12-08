/*******************************************************************************
 * Name        : mazesolver.cpp
 * Author      : Nicholas Cali
 * Date        : May 16, 2021
 * Pledge      : I pledge my honor that I have abided by the Stevens Honor System.
 * Description : Uses recursive backtracking to solve a maze.
 ******************************************************************************/
#include <iostream>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <stack>

using namespace std;

enum direction_t {
    NORTH, EAST, SOUTH, WEST
};

direction_t directions[] = {NORTH, EAST, SOUTH, WEST};

/**
 * Simple struct that represents a cell within the text-based maze.
 */
struct Cell {
    int row, col;

    /**
     * No-args constructor.
     */
    Cell() : row{0}, col{0} { }

    /**
     * Constructor that takes in (row, col) coordinates.
     */
    Cell(int _row, int _col) : row{_row}, col{_col} { }

    /**
     * Checks if two cells are equal.
     */
    bool operator==(const Cell &other) const {
        return row == other.row && col == other.col;
    }

    /**
     * Returns that cell reached from the current cell when moving in the
     * specified direction.
     */
    Cell adjacent_cell(const direction_t direction) const {
        switch (direction) {
            case NORTH:
                return Cell(row - 1, col);
            case EAST:
                return Cell(row, col + 1);
            case SOUTH:
                return Cell(row + 1, col);
            case WEST:
                return Cell(row, col - 1);
            default:
            	// Unknown direction -- just return a cell with the
            	// coordinates of the current cell.
                return Cell(row, col);
        }
    }

    /**
     * Allows for printing a cell from a cout statement.
     */
    friend std::ostream& operator<<(std::ostream& os, const Cell &cell) {
        os << "(" << cell.row << ", " << cell.col << ")";
        os.flush();
        return os;
    }
};

class MazeSolver {
public:
	/**
	 * Constructor for creating a MazeSolver. Takes as argument a string
	 * representing the filename of the text file containing the maze.
	 */
    explicit MazeSolver(const string &filename) :
        filename_{filename}, input_file_{filename.c_str()} {
        if (!input_file_) {
            throw runtime_error("File '" + filename + "' not found.");
        }
        input_file_.exceptions(std::ifstream::badbit);
        parse_file();
    }


    /**
     * Destructor. Used to free up memory allocated inside a MazeSolver.
     */
    ~MazeSolver() {
        // Free each row of the maze, then the array of rows. (The old code
        // called delete[] on filename_.c_str(), memory owned by the string.)
        for (int row = 0; row < num_rows_; row++) {
            delete [] maze_[row];
        }
        delete [] maze_;
    }

    /**
     * Returns the path length of the solution.
     */
    int path_length() const {
        // solve() counts every cell it marks on the final path
        return path_length_;
    }

    /**
     * Attempts to solve the maze and returns whether or not a solution exists.
     */
    bool solve() {
        return solve(start_);
    }

    /**
     * Prints the ASCII maze on the screen with cout statements.
     */
    void display_maze() const {
        for (int row = 0; row < num_rows_; row++) {
            for (int col = 0; col < num_cols_; col++) {
                cout << maze_[row][col];
            }
            cout << endl;
        }
    }

    static const int
		WALL_CHARACTER = '#',
		MARK_CHARACTER = '.',
		SPACE_CHARACTER = ' ';

private:
    string filename_;
    ifstream input_file_;
    char **maze_;
    int num_rows_, num_cols_, path_length_;
    Cell start_, end_;

    /**
     * Parses the text file so that upon successful completion of this method,
     * maze_ is a 2D array of characters, start_ and end_ represent the two
     * open cells in the exterior of the maze, and path_length_ is initialized
     * to 0.
     */
    void parse_file() {
        vector<string> v;
        string line;
        while (getline(input_file_, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back(); // Windows line endings
            }
            v.push_back(line);
        }

        num_rows_ = v.size();
        if (num_rows_ == 0) {
            throw runtime_error("File '" + filename_ + "' is empty.");
        }
        num_cols_ = v[0].length();
        if (num_cols_ == 0) {
            throw runtime_error("File '" + filename_ + "' is empty.");
        }

        vector<Cell> points = start_and_end_points(v);

        maze_ = new char*[num_rows_];
        for (int row = 0; row < num_rows_; row++) {
            maze_[row] = new char[num_cols_];
            for (int col = 0; col < num_cols_; col++) {
                // A short row is treated as walled off past its end
                maze_[row][col] = col < static_cast<int>(v[row].length())
                                  ? v[row][col] : WALL_CHARACTER;
            }
        }
        start_ = points[0];
        end_ = points[1];
        path_length_ = 0;
    }

    /**
     * Takes as input a vector of strings and returns a vector of exactly two
     * cells, representing the starting and ending points in the exterior walls
     * in the maze.
     */
    vector<Cell> start_and_end_points(const vector<string> &v) const {
        vector<Cell> points;
        stack<Cell> st;
        unsigned int last_row = num_rows_ - 1, last_col = num_cols_ - 1;

        // Walk the outer border once (each cell visited exactly once, corners
        // included) and collect the open cells.
        auto is_open = [&v](unsigned int row, unsigned int col) {
            return col < v[row].length() && v[row][col] == SPACE_CHARACTER;
        };
        for (unsigned int col = 0; col <= last_col; col++) {
            if (is_open(0, col)) {
                points.push_back(Cell(0, col));
            }
            if (last_row > 0 && is_open(last_row, col)) {
                points.push_back(Cell(last_row, col));
            }
        }
        for (unsigned int row = 1; row < last_row; row++) {
            if (is_open(row, 0)) {
                points.push_back(Cell(row, 0));
            }
            if (last_col > 0 && is_open(row, last_col)) {
                points.push_back(Cell(row, last_col));
            }
        }
        (void) st; // stack from the original skeleton, not needed

        size_t num_openings = points.size();
        if (num_openings == 0) {
            throw runtime_error("Maze has no openings.");
        } else if (num_openings == 1) {
            throw runtime_error("Maze has only 1 opening.");
        } else if (num_openings > 2) {
            throw runtime_error(
                    "Ambiguous path. Maze has more than 2 openings.");
        }
        return points;
    }

    /**
     * Attempts to solve the maze and mark the path from the starting cell to
     * the ending cell. Uses recursive backtracking to mark the path.
     */
    bool solve(Cell cell) {
        // Mark this cell as part of the path
        maze_[cell.row][cell.col] = MARK_CHARACTER;
        path_length_++;
        if (cell == end_) {
            return true;
        }
        // Try each direction in order (north, east, south, west)
        for (direction_t direction : directions) {
            Cell next = cell.adjacent_cell(direction);
            if (next.row >= 0 && next.row < num_rows_ &&
                next.col >= 0 && next.col < num_cols_ &&
                maze_[next.row][next.col] == SPACE_CHARACTER && solve(next)) {
                return true;
            }
        }
        // Dead end: unmark this cell and backtrack
        maze_[cell.row][cell.col] = SPACE_CHARACTER;
        path_length_--;
        return false;
    }
};

// /**
//  * Main function for reading the command line arguments and producing output.
//  */
int main(int argc, char *argv[]) {
    if (argc != 2) {
        cerr << "Usage: " << argv[0] << " <maze file>" << endl;
        return 1;
    }
    MazeSolver *maze_solver = NULL;
    try {
        maze_solver = new MazeSolver(argv[1]);
        if (maze_solver->solve()) {
            cout << "Solution exists: YES" << endl
                 << "Total moves:     " << maze_solver->path_length()
                 << endl << endl;
            maze_solver->display_maze();
        } else {
            cout << "Solution exists: NO" << endl;
        }
    } catch (const exception &e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    // Don't forget to delete the pointer to the maze solver.
    delete maze_solver;
    return 0;
}
