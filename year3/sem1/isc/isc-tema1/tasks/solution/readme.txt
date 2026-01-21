For first task lgc-otp i saw that the flag is encoded with xor with a key of same length (ceil and then *2 bytes)
I see that it depends on 2 random numbers from interval 1337, 10000 and i create a script decode_flag.py that
brute force all posibilities with numbers in this interval and check if decoded message contain "SpeishFlag" stop and print it

For second task with unexpected-ceo first i use cat on /etc/shadow and i found a hash for hr_sw337ie password, i create a script 
to brute force it (i know it's format Upper+Lower+digit+digit), in script brute_force_hash.py i use threads for each 2 Upper letters,
and on each thread generate al posibilites, hash it and then check if hashes are equal print password. I found hr_sw337ie password that is 
Xh35, then in ch13fexec directory i found that i have acl permisions to execute on that directory, i also tried to cat usual files like 
.profile, .bashrc and from .profile i found directory .local where in folder ceo-stash i founded a file named zflag.x, using sudo -l i saw 
that i can execute script generate_report.sh as sudo -u ch13fexec, also in this script i was able to inject my code like this "; my_code #" 
i injected "; cat /home/ch13fexec/.local/ceo-stash/zflag.x #" and in this way i found flag for this task

For third task binary-database i used ghidra to inspect server binary, i saw that i can send negative length to bypass if condition and to be able to overide 
memory that i want, (negative_number = number_that_i_want - 256), using objdump -d i founded db_first_flag() memory addres (0x080497f8), i overided return 
address of process_loop function to db_first_flag (to know how, i used gdb and breakpoint in loop function when i joined it i printed esp = 0xffffccdc then 
i breakpoint at a memory address where rbuf was already declared then printed &rbuf = 0xffffcc81, and difference was 91, in this way i know that i need to
write 91 bytes + 4 for return addres +4 (because of first push from function) + 4 (for magic argument of db_first_flag())), global_magix value i also found 
by printing it when run with gdb (=825458532 as int). to do all of described before i created crack_server.py, and after i test it localy i used same on remote 
server and i found last flag.
