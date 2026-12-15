// Lab 14 - Task 2: Sort the columns of a 2D array based on a given row
// Only the order of the columns changes, each column keeps its own elements in
// the same top to bottom order. Instead of moving whole columns during the sort,
// an index array of column numbers is sorted by the value in the chosen row, and
// the matrix is then rebuilt in that order. Insertion sort is used because it is
// stable, so columns with equal values in the key row keep their original order.
// Time O(c^2 + r*c) for r rows and c columns, extra space O(r*c).

#include <iostream>
#include <vector>
using namespace std;

void sortColumnsByRow(vector<vector<int>>& mat, int keyRow, bool ascending) {
    int rows = mat.size();
    int cols = mat[0].size();

    vector<int> order(cols);               // order[k] = original column that goes to position k
    for (int j = 0; j < cols; j++) order[j] = j;

    for (int i = 1; i < cols; i++) {
        int cur = order[i];
        int j = i - 1;
        // shift columns whose key value must come after cur
        while (j >= 0 && (ascending ? mat[keyRow][order[j]] > mat[keyRow][cur]
                                    : mat[keyRow][order[j]] < mat[keyRow][cur])) {
            order[j + 1] = order[j];
            j--;
        }
        order[j + 1] = cur;
    }

    vector<vector<int>> result(rows, vector<int>(cols));
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            result[r][c] = mat[r][order[c]];
    mat = result;
}

void printMatrix(const vector<vector<int>>& mat) {
    for (const auto& row : mat) {
        for (int x : row) cout << x << "\t";
        cout << endl;
    }
}

int main() {
    int rows, cols;
    cout << "Enter number of rows and columns: ";
    cin >> rows >> cols;
    if (rows <= 0 || cols <= 0) {
        cout << "Dimensions must be positive." << endl;
        return 0;
    }

    vector<vector<int>> mat(rows, vector<int>(cols));
    cout << "Enter the elements row by row:" << endl;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) cin >> mat[i][j];

    int keyRow;
    cout << "Enter the row index to sort by (0 to " << rows - 1 << "): ";
    cin >> keyRow;
    if (keyRow < 0 || keyRow >= rows) {
        cout << "Invalid row index." << endl;
        return 0;
    }

    int choice;
    cout << "Sorting order (1 = Ascending, 2 = Descending): ";
    cin >> choice;

    cout << "\nOriginal array:" << endl;
    printMatrix(mat);

    sortColumnsByRow(mat, keyRow, choice == 1);

    cout << "\nAfter sorting columns by row " << keyRow
         << (choice == 1 ? " (ascending):" : " (descending):") << endl;
    printMatrix(mat);
    return 0;
}
