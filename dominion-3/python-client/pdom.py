from Tkinter import *
from ScrolledText import ScrolledText
from socket import *
#from time import sleep

sock = socket(AF_INET, SOCK_STREAM)

# get_serv_string() reads data from the server until the server returns
# (at the end of its text) the characters 'OK\n'.
def get_serv_string():
    serv_data = sock.recv(1024)
    #sleep(1)
    while 1:
	if (len(serv_data) > 3):
	    if (serv_data[-3:] == 'OK\n'):
		break
	serv_data = serv_data + sock.recv(1024)
    return serv_data

def msg(text):
    msg_win.insert('end', text)

def start_connection():
    HOST = 'papageno.lanl.gov'
    PORT = 4430
    try_to_connect_msg = 'Trying to connect to host ' + HOST + ' at port ' + '%(PORT)d' % vars() + '\n'
    msg(try_to_connect_msg)
    sock.connect(HOST, PORT)
    serv_data = get_serv_string()
    msg(serv_data)

def quit():
    print('Quitting; good bye...')
    msg('Quitting; good bye...\n')
    control_win.quit()
    msg_win.quit()
    sock.shutdown(2)
    exit(0)

def play():
    msg('Beginning to play\n')
    sock.send('HELP\n')
    serv_data = get_serv_string()
    msg(serv_data)

def send_commands():
    sock.send('HELP\n')
    #sleep(2)
    data = sock.recv(1024)
    msg(data)

main_rame = Frame()
main_frame.pack()
top_frame = Frame(main_frame)
top_frame.pack(side=TOP)
Label(top_frame, text='Dominion -- Python client').pack(side = TOP)
serv_host_text = Text(top_frame)
serv_host_text.
Button(control_win, text='connect', command=start_connection).pack(side = LEFT)
Button(control_win, text='play', command=play).pack(side = RIGHT)
Button(control_win, text='quit', command=quit).pack(side = RIGHT)

msg_frame = Toplevel()
Label(msg_frame, text='messages').pack(side = TOP)
msg_win = Text(msg_frame)
msg_win.pack(side = BOTTOM)
msg_win.insert('end', 'sample text\n')

cmd_frame = Toplevel()
Label(cmd_frame, text='commands').pack(side = LEFT)
Button(cmd_frame, text='send', command=send_commands).pack(side = RIGHT)
cmd_win = Text(cmd_frame)
cmd_win.pack(side = BOTTOM)
cmd_win.insert('end', 'sample text\n')

mainloop()
