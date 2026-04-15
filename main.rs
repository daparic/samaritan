#![allow(invalid_reference_casting)]

fn cppsnippet1() {
    let x = 123;
    let y = &x as *const i32 as *mut i32;
    unsafe {
        *y = 69;
    }
    println!("x = {}", x);
}

fn csnippet1() {
    println!("[csnippet1]");
    let x = 123;
    let y = &x as *const i32 as *mut i32;
    unsafe {
        *y = 69;
    }

    if x == 123 {
        println!("merry xmas1");
    }
    if unsafe { *y == 69 } {
        println!("happy new year");
    }

    println!("address of x = {:p}", &x);
    println!("address of y = {:p}", y);

    println!("x = {}", x);
}

fn cppsnippet2() {
    println!("[cppsnippet2]");
    let x = 123;
    let y = &x as *const i32 as *mut i32;
    unsafe {
        *y = 69;
    }

    if x == 123 {
        println!("merry xmas!");
    }
    if unsafe { *y == 69 } {
        println!("happy new year");
    }

    println!("address of x: {:p}", &x);
    println!("address of y: {:p}", y);

    println!("x = {}", x);
}

fn main() {
    cppsnippet1();
    csnippet1();
    cppsnippet2();
}
