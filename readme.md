<p align="center">
  <br>
  <strong>Rethinking of zero-cost abstractions for C</strong>
  <br>
  <br>  
  <a href="https://github.com/wault-lang/wault/releases/latest">
    <img src="https://img.shields.io/github/release/wault-lang/wault.svg">
  </a>
  <a href="https://github.com/wault-lang/wault/blob/main/docs/langspec.md">
    <img src="https://img.shields.io/badge/learn-read_the_docs-blue">
  </a>
  <a href="https://opensource.org/licenses/MIT">
      <img src="https://img.shields.io/badge/License-MIT-orange.svg" alt="License MIT">
  </a>
</p>

# The Wault Programming Language

**Wault** is a minimalist systems programming language designed as a direct, pragmatic evolution of C. It preserves 100% C ABI compatibility and full manual control over memory while eliminating headers, pointer decay, and macro-based generics.

### Key Features

* **C ABI Native:** Predictable symbol mangling (`mod__type__fn`) and direct interoperability with existing C libraries without FFI overhead.
* **Static Contracts:** Compile-time interfaces (`contract` + `bind`) resolved via monomorphization - zero runtime overhead, no vtables.
* **Structured Error Handling:** Language-level analog of rust's `Result<T, E>`, `ensure` propagation, and deterministic function footers (`error:`, `always:`) instead of hidden `defer` stacks.

### Quick Example

```c
module main;

import std.c.stdio;

contract Printable<S> {
    void print(S *self);
};

struct User {
    char[] name;
    u32 age;
};

bind Printable for User;

void User.print(User *self) {
    // Direct C-style output
    printf("User: %s (%d)\n", self.name.ptr, self.age);
}

void log_item<Printable T>(T *item) {
    item.print(); // Monomorphized at compile time to User__print(item)
}

User!char[] create_user(char[] raw_name, u32 age) {
    if (raw_name.len == 0) {
        fail "name cannot be empty";  // to footer error, by default declared as error(E e): return e;
    }

    char[] buf = alloc<char>(raw_name.len);
    memcpy(buf.ptr, raw_name.ptr, raw_name.len);

    return .{ .name = buf, .age = age };  // to footer ok, by default declared as ok(T t): return t;
}

u32 main() {
    User u = try create_user("Alice", 28);  // if E, then 
    log_item(&u);

    free(u.name);
    return 0;

error(char[] msg):
    printf("Error: %s\n", msg);
    return 1;
}
```

### Status

Wault is currently in early active development (pre-MVP). Check out the [Language Specification](docs/langspec.md) to follow the design progress.

### License

Wault is licensed under the [MIT License](https://opensource.org/licenses/MIT).
