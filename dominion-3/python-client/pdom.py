from Tkinter import *
from ScrolledText import ScrolledText
from socket import *
from time import sleep

sock = socket(AF_INET, SOCK_STREAM)

def get_serv_string():
	serv_data = sock.recv(1024)
	print "first time"
	print serv_data
	while not (serv_data[-4:-2] == "OK\n"):
		serv_data = serv_data + sock.recv(1024)
		print "in loop"
		print serv_data[-4:-2]
		print serv_data
		msg(serv_data)
	return serv_data

def msg(text):
	msg_win.insert('end', text)

def connect():
	HOST = 'sarastro.lanl.gov'
	PORT = 4430
	msg('Trying to connect to host ')
	msg(HOST)
	msg(' at port ')
	msg(PORT)
	msg('\n')
	sock.connect(HOST, PORT)
	# sleep(2)
	# data = sock.recv(1024)
	data = get_serv_string()
	msg(data)
	sock.send("HELP\n")
	sleep(2)
	data = sock.recv(1024)
	msg(data)

def quit():
	print('Quitting; good bye...')
	msg('Quitting; good bye...\n')
	control_win.quit()
	msg_win.quit()
	sock.shutdown(2)
	exit(0)

def play():
	msg('Beginning to play\n')

def send_commands():
	sock.send('HELP\n')
	sleep(2)
	data = sock.recv(1024)
	msg(data)

control_win = Frame()
control_win.pack()
Label(control_win, text='Dominion -- Python client').pack(side = TOP)
Button(control_win, text='connect', command=connect).pack(side = LEFT)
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
