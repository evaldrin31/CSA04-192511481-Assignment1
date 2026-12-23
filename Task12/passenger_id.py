# Task 12: passenger numbers for the cloud. a simple hash can be undone by trying all numbers, a keyed hash cannot
import hashlib, hmac, secrets, time, sys
from multiprocessing import Pool
CARD = 20481733                                # invented 8-digit smart-card number
def search(a):
    lo, hi, target = a; h = hashlib.sha256
    for n in range(lo, hi):
        if h(b'%08d' % n).digest() == target: return n
    return None
if __name__ == '__main__':
    plain = hashlib.sha256(b'%08d' % CARD).digest(); key = secrets.token_bytes(32); keyed = hmac.new(key, b'%08d' % CARD, hashlib.sha256).digest()
    print('sent to the cloud, simple hash:', plain.hex()[:32], '...'); print('sent to the cloud, keyed hash: ', keyed.hex()[:32], '...')
    for name, target in (('simple hash', plain), ('keyed hash', keyed)):
        t = time.time(); parts = [(i * 10**6, (i + 1) * 10**6, target) for i in range(100 if name == 'keyed hash' else 100)]; found = None; done = 0
        with Pool() as p:
            for r in p.imap(search, parts):
                done += 1
                if r is not None: found = r; p.terminate(); break
        t = time.time() - t
        print(f"{name}: {'card number %08d found' % found if found is not None else 'no card number found'} after {done} million tries in {t:.0f} s")
    same = hmac.new(key, b'%08d' % CARD, hashlib.sha256).digest() == keyed
    print('the same card gives the same keyed hash again:', same, '- trips can still be counted, but only the metro has the key')
