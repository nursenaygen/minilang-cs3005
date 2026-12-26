// Nested loops: a triangular multiplication table
let row = 1;
while (row <= 3) {
    let col = 1;
    while (col <= row) {
        print(row, "x", col, "=", row * col);
        col = col + 1;
    }
    row = row + 1;
}
