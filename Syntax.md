# N++ Language

## Variables:
To declare a variable:
```cpp
let /*name*/: /*type*/ = /*value*/
```

To declare a constant:
```cpp
set /*name*/: /*type*/ = /*value*/
```

To declare arrays, strings or pointers use the `<>` operators:
```cpp
let /*name*/: array</*type*/> = [/*values*/]
```

### Examples:
```cpp
// Variables:
let a: int = 0;
let b: float = 0.0;
let c: bool = false;

// Consts:
set d: int = 1;
set e: bool = true;

// Arrays:
let arr: array<int, 3> = [1, 2, 3];

let f: string<5> = "hello"; // Same:
let g: array<char, 5> = ['h', 'e', 'l', 'l', 'o'];

set h: array<string<5>, 3> = ["one", "two", "three"];

// Pointers:
let i: ptr<...> = null;
let j: ptr<int> = &a;
let k: ptr<int> = arr;
```

> [!IMPORTANT]
> ptr<...> == array<..., ...>
> array<char, ...> == string<...>

## Operators:
The language supports all general operators (`+`, `*`, `==`, `!=`, `&`, ...).

### Examples:

```cpp
let a: int = 5;
let b: int = 10;

let c: int = a + b; // Addition
let d: int = a - b; // Subtraction
let e: int = a * b; // Multiplication
let f: int = a / b; // Division
let g: int = a % b; // Modulus

let h: bool = a == b; // Equal
let i: bool = a != b; // Not equal
let j: bool = a < b; // Less than
let k: bool = a > b; // Greater than
let m: bool = a <= b; // Less than or equal to
let n: bool = a >= b; // Greater than or equal to

let o: ptr<int> = &a;
```

## Conditions:
The language supports `if`, `elif`, and `else` capabilities:

```cpp
if (/*condition*/) {/*...*/}
elif (/*condition*/) {/*...*/}
else {/*...*/}
```

### Example:
```cpp
let a: int = 5;
let b: int = 10;

if (a < b) {
    // Do something
} elif (a > b) {
    // Do something else
} else {
    // Do another thing
}
```

## Loops:
The language supports `for` and `while` loops:

```cpp
for (/*initilization*/;/*condition*/; /*increment*/) {/*...*/}

while (/*condition*/) {/*...*/}
```

### Examples:

```cpp
for (let i: int = 0; i < 10; i = i + 1) {
    // Repeat this
}

while (a < b) {
    // Repeat that
}
```

## Functions:
The language supports normal function declaration:

```cpp
func /*function_name*/(/*parameters*/) -> /*return_type*/ { /*...*/ }

/*function_name*/(/*arguments*/) // Calling Functions
```

### Examples:
```cpp
func add(a: int, b: int) -> int { // Function with return type
    return a + b;
}

func printHello() { // Function with no return type
    print("Hello, World!");
}

func printString(s: string<...>) {
    print(s);
}

print(add(5, 10));
printHello();
printString("This is a test string.");
```

## Classes:
The language supports basic Object Oriented Programing:

```cpp
class /*class_name*/ {
public:
    func /*class_name*/(/*parameters*/) {/*...*/}; // Constractor

    /*...*/

private:
    /*...*/
};
```

### Examples:
```cpp
class Person {
public:
    func Person(age: int) {
        /*...*/
    }

private:
    let _age: int;
};
```

## Built-in Functions:
The language supports some basic built-in functions:

```cpp
func print(string<...>, ...) {/*...*/}

func input() -> string<...> {/*...*/} // Returns a heap object

func getChar() -> char {/*...*/}

func new(count: int, type: TYPE) -> ptr<...> {/*...*/}

func getLength(string<...>) -> int {/*...*/}
```

### Examples:
```cpp
print("?, ?", 1, 2.0); // Would print: 1, 2.0

let name: string<...> = input(); //name would be a string of the input - a heap allocated null terminated char array.

let chr: char = getChar();
// chr is now the one entered char

let arr: ptr<int> = new(10, int); // arr is now an array of 10 ints
```
