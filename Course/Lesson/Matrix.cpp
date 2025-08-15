# include <iostream>
# include <vector>
# include <tuple>

class SparseMatrix {
    public:
        SparseMatrix(int row, int col) : _row(row), _col(col) {};
        // 後面加 const 表示 這些函式不會修改物件內部資料成員。
        // 除非是 mutable 的
        int getRow() const { return _row; };
        int getCol() const { return _col; };
    private:
        // 檢查索引是否在合法範圍內的私有方法，如果不合法，會丟出 std::out_of_range 例外
        void _checkIndexAndThrow(int i, int j) const {
            if (i < 0 || i >= _row || j < 0 || j >= _col)
                throw std::out_of_range("Index out of bounds");
        }
    private:
        // data: {row, col, value}, stored in row-major order
        std::vector<std::tuple<int, int, int>> _data;
        int _row, _col;
};

// 問題
// 1 可讀性更高或需要操作方便，也可以考慮改成
//   這樣 data[i].row 也比 get<0>(data[i]) 好懂一點 
/*
struct Element {
    int row;
    int col;
    int value;
};
std::vector<Element> _data;
*/


