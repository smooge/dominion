from Tkinter import *
from ScrolledText import ScrolledText
from socket import *

def connect():
	HOST = 'sarastro.lanl.gov'
	PORT = 4430
	s = socket(AF_INET, SOCK_STREAM)
	print 'Trying to connect to host '
	print HOST
	print ' at port '
	print PORT
	s.connect(HOST, PORT)
	# s.send('HELP')

def quit():
	print 'Quitting; good bye...'
	message_win.insert(text='Quitting; good bye...')
	sleep(20)
	control_win.quit()

def play():
	print 'Beginning to play'

control_win = Frame()
control_win.pack()
Label(control_win, text='Dominion -- Python client').pack(side = TOP)
Button(control_win, text='connect', command=connect).pack(side = LEFT)
Button(control_win, text='play', command=play).pack(side = RIGHT)
Button(control_win, text='quit', command=quit).pack(side = RIGHT)

message_frame = Toplevel()
#message_win.pack()
#Label(message_frame, text='messages').pack(side = TOP)
message_win = ScrolledText(message_frame, {'height':30, 'width':90, Pack:{}})
#message_win.pack(side = BOTTOM)
message_win.insert('(0.0)', 'this is the message window')

mainloop()
