// Logical operators avoid an invalid calculation
let x = 0;
if (x != 0 && 10 / x > 2) {
    print("Condition satisfied");
} else {
    print("Division avoided");
}
if (x == 0 || 10 / x > 2) {
    print("Still safe");
}
