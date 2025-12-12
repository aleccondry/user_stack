use anyhow::Result;

#[unsafe(no_mangle)]
extern "C" fn ubx_out_test() -> i32 {
    match out_test() {
        Ok(_) => 0,
        Err(e) => {
            eprintln!("Error in out_test: {}", e);
            -1
        }
    }
} 

fn out_test() -> Result<()> {
    println!("Starting Rust crate...");
    test_func1();
    test_func2();
    test_func3(10, 20);

    Ok(())
}

fn test_func1() {
    unsafe { bindings::ubx_test_func1() };
}

fn test_func2() {
    let result = unsafe { bindings::ubx_test_func2() };
    println!("ubx_test_func2 returned: {}", result);
}

fn test_func3(a: i32, b: i32) {
    let result = unsafe { bindings::ubx_test_func3(a, b) };
    println!("ubx_test_func3({}, {}) returned: {}", a, b, result);
}

mod bindings {
    include!(concat!(env!("OUT_DIR"), "/ubx_test.rs"));
}
