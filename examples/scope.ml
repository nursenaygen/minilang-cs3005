// Shadowing, outer assignment and local variables
let x = 10;
{
    let x = 20;
    print(x);
}
print(x);
{
    let five = 5;
    x = x + five;
}
print(x);
