# Task 12: radio messages for the driverless train, each with a counter and a signature (HMAC)
import hashlib, hmac, secrets, struct, time
key = secrets.token_bytes(32); last = 0
def send(n, text, k=key):
    m = struct.pack('>Q', n) + text
    return m + hmac.new(k, m, hashlib.sha256).digest()
def receive(m):
    global last
    if not hmac.compare_digest(hmac.new(key, m[:-32], hashlib.sha256).digest(), m[-32:]): return 'refused, wrong signature'
    n = struct.unpack('>Q', m[:8])[0]
    if n <= last: return 'refused, old message'
    last = n
    return 'accepted: ' + m[8:-32].decode()
a = send(1, b'drive to signal 14')
print('message from the control room      ', receive(a))
print('the same message sent again        ', receive(a))
print('text changed on the way            ', receive(send(2, b'drive to signal 14').replace(b'14', b'19')))
print('message of an attacker without key ', receive(send(3, b'open the doors', secrets.token_bytes(32))))
print('next message from the control room ', receive(send(4, b'stop at signal 14')))
N = 100000; t = time.perf_counter()
for i in range(N): receive(send(10 + i, b'drive to signal 14'))
print(f'signing and checking takes {(time.perf_counter() - t) / N * 1e6:.1f} us per message, a message is sent every 200,000 us')
