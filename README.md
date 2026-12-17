# What's this

A small toy compiler written in C. Contains a simple lexer, analyzer and VM. Small and statically typed.
Very much a work-in-progress that gets picked up whenever time allows and it's fun enough to work on.

This is a personal project, and probably nothing you should aspire to get working.

Example:

```
fn main() {
    // Add two numbers: 
    let sum = add(2.0, 3.0);
    print(sum);
}

fn add(a: float, b: float) -> float {
    return a + b;
}
```

Check the examples folder for more.
