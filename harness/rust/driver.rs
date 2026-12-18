use std::io::{self, Write};
use std::fs::{read, File};

fn take_length(data: &mut &[u8]) -> usize {
    let (head, rest) = data.split_at(4);
    *data = rest;
    u32::from_le_bytes(head.try_into().unwrap()) as usize
}

fn main() -> io::Result<()> {
    std::hint::black_box((&PAD, env!("BEE_NONCE")));
    let mut args = std::env::args().skip(1);
    let bytes = read(args.next().unwrap_or("/cases/cases".into()))?;
    let mut out = io::BufWriter::new(File::create(args.next().unwrap_or("/answers/answers".into()))?);
    let mut cases = &bytes[..];
    let mut i = 0u32;
    while !cases.is_empty() {
        let size = take_length(&mut cases);
        let (mut case, rest) = cases.split_at(size);
        cases = rest;
        let n = take_length(&mut case);
        let (s, arg) = case.split_at(n);
        let mut result = s.to_vec();
        port::apply(&mut result, arg);
        out.write_all(&i.to_le_bytes())?;
        out.write_all(&[0])?;
        out.write_all(&u32::try_from(result.len()).unwrap().to_le_bytes())?;
        out.write_all(&result)?;
        i += 1;
    }
    out.flush()
}
