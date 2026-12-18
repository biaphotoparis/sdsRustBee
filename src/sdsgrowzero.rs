use alloc::vec::Vec;

/// Grow `s` with zero bytes up to the length given by `arg` (u32 little-endian).
/// Never shortens `s`.
pub fn apply(s: &mut Vec<u8>, arg: &[u8]) {
    let mut raw = [0u8; 4];
    let n = if arg.len() < 4 { arg.len() } else { 4 };
    raw[..n].copy_from_slice(&arg[..n]);
    let target = u32::from_le_bytes(raw) as usize;
    if target > s.len() {
        s.resize(target, 0);
    }
}
