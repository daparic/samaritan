# A Modest Samaritan's Rust Tutorial

Rust is hard-to-get. I started trying to learn it in 2020 in an on & off basis, yet when I tried to 
resume my education in 2026, I still don't get it. Perhaps it is due to the feeling of being mangled 
after years of trying, made me realized that maybe I started on the wrong footing. I am beginning to
see that the many intellectually dishonest tutorials, full of gimmicks and hollow promises is the root
cause of the problem. The right footing to truly understand Rust is to first understand the dangers
of C and how it is even more dangerously addressed by C++. It's like trying to learn to play the piano.
One must start at the right fingering and body posture. To learn Rust effectively, confront all the pains
early on and gradually build on small victories. Contrast this to a Javascript/Python programmer
who rush his way in this journey, and ended up in place of despair and where there is gnashing of teeth.

## Chapter 1: The Broken Promise of `const`

### C's Gentleman's Agreement

In the early days, C programmers invented `const` as a way to make a promise: *"I will not modify this."*

```c
// helper.c
void csnippet1()
{
    const int x = 123;
    int* y = &x;   // warning: discards 'const' qualifier
    *y = 69;
    printf("x = %d\n", x);
}
```

The compiler believed the programmer was well-intentioned. After all, C was built on trust — the language of systems programmers who knew what they were doing. When `csnippet1` silently strips the `const` off `x` and writes through `y`, `gcc` raises an eyebrow (`-Wdiscarded-qualifiers`) but ultimately steps aside:

```
helper.c:6:14: warning: initialization discards 'const' qualifier from pointer target type
     int* y = &x;
              ^~
```

A warning. A polite suggestion. The code compiles. The behaviour is undefined — `x` sits in read-only storage and `*y = 69` is a loaded gun pointed at the runtime — but C lets you pull the trigger yourself.

This was the gentleman's agreement: `const` was a *convention*, not a *contract*. The type system annotated intent but did not enforce it.

---

### C++ Calls the Bluff

Decades later, C++ arrived with a different philosophy. Bjarne Stroustrup had watched too many C programs shoot themselves in the foot through exactly this kind of implicit `const`-stripping. C++ decided the compiler should enforce what the programmer declares.

```cpp
// main.cpp
void cppsnippet1()
{
    const int x = 123;
    int* y = &x;   // error: invalid conversion from 'const int*' to 'int*'
    *y = 69;
    std::cout << "x = " << x << std::endl;
}
```

`g++` refuses entirely:

```
main.cpp:8:14: error: invalid conversion from 'const int*' to 'int*' [-fpermissive]
     int* y = &x;
              ^~
```

Not a warning. An **error**. The same line of code that C allowed with a shrug, C++ rejects at the gate. No `-Werror` flag needed — this is not a stylistic concern escalated to an error, it is a genuine type mismatch. A `const int*` and an `int*` are different types, and the implicit conversion between them is forbidden.

---

### What Changed, and Why It Matters

The shift from `csnippet1` to `cppsnippet1` captures something deeper than syntax. Both snippets are identical in intent and identical in their undefined behaviour. The difference is *when* the language intervenes.

| | C (`csnippet1`) | C++ (`cppsnippet1`) |
|---|---|---|
| Compiler | `gcc` | `g++` |
| Diagnosis | Warning (`-Wdiscarded-qualifiers`) | Hard type error |
| Needs `-Werror` to stop compilation? | Yes | No |
| Philosophy | Trust the programmer | Enforce the declaration |

C treated `const` as documentation. C++ treated it as part of the type. Once `const` became load-bearing in the type system, the compiler could catch an entire class of bugs — unintended mutation, aliasing of read-only memory, silent undefined behaviour — before a single instruction executed.

This is the pattern Rust would later take to its logical conclusion: if you declare something immutable, the compiler does not warn you when you violate it. It refuses to build.

The road from `warning` to `error` to *"the concept doesn't exist"* is the story of how systems languages learned to say no.

---

## Chapter 2: The Ghost Variable

### Forcing the Compiler's Hand

`cppsnippet1` would not compile. A frustrated programmer, determined to make it work, reaches for a cast — the blunt instrument that tells the type system: *"I know better than you."*

Two spellings, same outcome:

```cpp
// C-style cast — the sledgehammer
int* y = (int*)&x;

// const_cast — the C++ scalpel, same result
int* y = const_cast<int*>(&x);
```

Both silence the error. Both produce identical binaries. The program compiles and runs. And then it prints something unexpected.

---

### Three Functions, One Surprise

Running the three functions side by side reveals a crack in reality:

```
[csnippet1]           // C
happy new year
address of x = 00000062f9fff7a4
address of y = 00000062f9fff7a4
x = 69

[cppsnippet2]         // C++, C-style cast
merry xmas!
happy new year
address of x: 0x62f9fff7a4
address of y: 0x62f9fff7a4
x = 123

[cppsnippet2_1]       // C++, const_cast
merry xmas!
happy new year
address of x: 0x62f9fff7a4
address of y: 0x62f9fff7a4
x = 123
```

Read the C++ output slowly.

`&x` and `y` hold the **same address**. There is one location in memory. The program wrote `69` into it through `y`. Then it read `*y` and got `69` — "happy new year". Then it read `x` and got `123` — "merry xmas!". 

One address. Two values. Depending on the name you use to read it.

---

### What Is Actually Happening

The behaviour diverges because C and C++ have fundamentally different ideas about what `const int x = 123` *means*.

**In C**, `const` is a storage qualifier. It tells the compiler the variable should not be modified, but `x` is still a runtime variable. When C evaluates `printf("x = %d\n", x)`, it emits a memory load — it goes to the address of `x` and reads whatever is there. The write through `y` already changed that memory to `69`. So C faithfully reports:

```
x = 69        // C read from memory, found what was actually written there
```

Notice also what C does *not* print: `"merry xmas1"`. The check `if (x == 123)` resolved to false at runtime, because C read `x` from memory and found `69`.

**In C++**, `const int x = 123` where `123` is a compile-time literal is treated as a **compile-time constant**. The compiler folds `x` into the literal `123` everywhere it appears — it is as if the compiler performed a global search-and-replace of `x` with `123` before generating any code. When `g++` compiles `if (x == 123)` it emits `if (123 == 123)` — always true, no memory load. When it compiles `std::cout << "x = " << x`, it emits the literal `123` — no memory load.

The write through `y` still happens. The memory at `&x` genuinely contains `69`. You can prove it: `*y == 69` is true and prints "happy new year". But every direct access to `x` by name bypasses that memory entirely and uses the baked-in constant. The variable has become a ghost — it occupies an address, can be written to, but its name no longer refers to what is there.

| | `csnippet1` (C) | `cppsnippet2` / `cppsnippet2_1` (C++) |
|---|---|---|
| `x == 123` at runtime | **false** — memory was `69` | **true** — compiler substituted literal |
| `*y == 69` at runtime | true | true |
| `x = …` prints | `69` — read from memory | `123` — baked-in constant |
| Cast needed to compile? | No (warning only) | Yes — C-style or `const_cast` |

---

### The Lesson the Cast Cannot Teach You

Both `(int*)&x` and `const_cast<int*>(&x)` achieve the same thing: they suppress the error and let the code reach the runtime. Neither one changes the C++ compiler's treatment of `x` as a compile-time constant. The cast buys you a binary — it does not buy you the behaviour you had in C.

This is the cost the chapter title warned about. You forced the compiler to accept the code. The compiler accepted it. And then, having accepted it, the compiler went ahead and optimised `x` into a constant anyway — because you told it `x` was `const`, and in C++ that promise carries weight even when you break it behind the compiler's back.

Undefined behaviour in C++ does not always mean a crash or garbled output. Sometimes it means the program runs, produces results, and those results are subtly, silently wrong in a way that is very hard to debug — because the same variable reads differently depending on whether you access it by name or by pointer.

C warned you and let you through. C++ blocked you, and when you forced your way through, it handed you a ghost.

---

## Chapter 3: Rust's Refusal and The Posture of Danger

Having seen how C warns you and C++ hands you a ghost, we now turn to Rust. As a language designed to eliminate the very class of bugs that `csnippet1`, `cppsnippet2`, and `cppsnippet2_1` demonstrate, how does Rust handle the same sequence of events?

If we directly translate the broken promise into Rust, as seen in the equivalent C/C++ functions `csnippet1`, `cppsnippet2`, and `cppsnippet2_1` mirrored in `main.rs`, it looks like this:

```rust
// main.rs
fn cppsnippet1() {
    let x = 123;
    let y = &x as *const i32 as *mut i32;
    unsafe {
        *y = 69;
    }
    println!("x = {}", x);
}
```

If you try to compile this code cleanly, Rust does not just emit a polite warning like C, nor does it hand you a ghost variable obscured by a sledgehammer cast like C++. Modern Rust recognizes what C and C++ permitted: casting from an immutable reference `&x` to a mutable pointer `*mut i32` and writing to it is automatic Undefined Behavior (UB).

To prevent this, the compiler catches the act and triggers the `invalid_reference_casting` lint, which errors out and halts the build entirely.

To even write the equivalents of `csnippet1`, `cppsnippet2`, and `cppsnippet2_1` in `main.rs` and make them compile so we can observe their behavior, we must force the compiler to permit this specific atrocity by adding a crate-level bypass at the very top of `main.rs`:

```rust
#![allow(invalid_reference_casting)]
```

### The Emulation of Danger

By adding this attribute at the top of the file, we are explicitly adopting the dangerous C/C++ posture. We are asserting to the compiler, *"I know this is Undefined Behavior, let me break the rules."* 

But Rust demands even more. Unlocking the lint at the top of the file is not enough; where the actual memory mutation takes place, you are still forced to wrap the code inside an `unsafe` block:

```rust
    let x = 123;
    let y = &x as *const i32 as *mut i32; // The rebellious cast
    unsafe {
        *y = 69; // The dangerous mutation
    }
```

Rust refuses to let you implicitly and silently corrupt an immutable value. You must deliberately suppress the compiler guards at the front door (`#![allow(invalid_reference_casting)]`), and then you must still write the word `unsafe` explicitly right at the scene of the crime.

The proper posture for learning Rust is to appreciate this exact contrast. When Rust stops your compile, it is not arbitrarily fighting you; it is forcing you to make your dangerous intents visible. It makes you declare your actions before it hands you the gun, bringing the invisible undefined behaviors of C/C++ out into the open.

### The Lingering Ghost of Undefined Behavior

It is critical to note that suppressing the compiler lint does **not** make the code safe or well-defined. By using `#![allow(invalid_reference_casting)]`, we are merely tying a blindfold over the compiler's eyes. In its current posture, `main.rs` still fundamentally contains Undefined Behavior.

By casting an immutable reference `&x` to a mutable pointer and mutating the underlying value, we've broken the core immutability contract that the Rust compiler (and its LLVM backend) rely on for optimizations. 

Because of this, the exact same "ghost variable" anomaly we observed in C++ may easily manifest in our Rust code. While running the current `main.rs` might dutifully print `69` today because the unoptimized binary loads the value from memory, the compiler is fully within its rights to break the logic. The moment an optimization pass decides to fold or inline `x` as the constant `123`, the ghost variable returns—leaving you with a program where direct reads yield one value, and memory references yield another.

Rust's extreme strictness at compile-time exists precisely because surviving the build process is not enough. The `invalid_reference_casting` lint exists to ensure that when you read a value, you get exactly what is there, free of ghosts and undefined illusions.

---

## Chapter 4: Honesty and Interior Mutability

If we accept that the dangerous posture of `main.rs` is inherently flawed, does that mean Rust simply forbids the design pattern altogether? What if we actually *need* to pass around an immutable reference but occasionally update the value behind it—like updating a cache, a lazy evaluation flag, or a hit counter?

If you restrict yourself to **Safe Rust**, there is absolutely no equivalent construct that allows you to sneakily mutate behind an immutable reference `&T`. Safe Rust unequivocally forbids it.

However, Rust's profound realization is that if you need this capability, you shouldn't lie to the compiler by casting away immutability. Instead, you should declare your intent in the type system. Rust provides a completely safe, mathematically sound equivalent for this pattern known as **Interior Mutability**:

```rust
use std::cell::Cell;

fn safe_rust_equivalent() {
    // We declare the integer inside a Cell.
    // The variable 'x' itself is immutable.
    let x = Cell::new(123);
    
    // We can take 'immutable' shared references to it!
    let y = &x;

    // We can change the value through the immutable reference
    // perfectly safely, without any `unsafe` block!
    y.set(69);

    println!("x = {}", x.get()); // Prints 69 reliably every time.
}
```

### Exorcising the Ghost

Why does this not cause the "Ghost Variable" Undefined Behavior we saw when forcing the mutation with pointers? 

Because `Cell<T>` is built on top of a core primitive called `UnsafeCell<T>`. This type is highly special: it actively communicates with the Rust compiler and the LLVM backend. 

When LLVM sees an `UnsafeCell`, it is instructed: *"Do NOT assume this value is a constant. Do NOT fold it. Every time you read it, you must fetch it fresh from memory, even if you are accessing it via a shared reference."* 

By using `Cell<T>`, you get the exact capability you wanted in C/C++—mutating a 'read-only' variable—but because you were honest with the type system, the compiler optimizes it correctly, leaving you with 100% Safe Rust and zero Undefined Behavior.
