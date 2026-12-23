struct Train { door: [i32; 4], speed_limit: i32 }
fn main() {
    let mut t = Train { door: [0; 4], speed_limit: 80 };
    let number: usize = std::env::args().nth(1).and_then(|x| x.parse().ok()).unwrap_or(4);
    match t.door.get_mut(number) {
        Some(d) => { *d = 1; println!("Rust: door {} opened, speed limit is now {} km/h", number, t.speed_limit) }
        None => println!("Rust: door {} refused, speed limit is still {} km/h", number, t.speed_limit),
    }
    t.door[number] = 1;     // the unchecked way of writing it is checked too: the program stops here
    println!("never reached for door 4");
}
