from Tkinter import *
from ScrolledText import ScrolledText
from socket import *
import sys
#from time import sleep

# set some global variables, until I learn better how to do
# this in python (maybe via modules)
sock = None
nation = 'dude, give a nation name!'
passwd = 'dummy_passwd'
main_frame = None

mapW_height = 300
mapW_width = 300
map_canvas = None

sectW_height = 140
sectW_width = 110
sect_canvas = None


def parse_options():
    global nation
    if (len(sys.argv) > 1):
	nation = sys.argv[1]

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

# serv_send_get() sends a string to the server and receives the data
# back; the received data is returned
def serv_send_get(str):
    sock.send(str)
    serv_data = get_serv_string()
    return serv_data

def msg(text):
    msg_win.insert('end', 'SERVER:\n')
    msg_win.insert('end', text)

def start_connection():
    global sock
    sock = socket(AF_INET, SOCK_STREAM)
    HOST = 'sarastro.lanl.gov'
    PORT = 4430
    try_to_connect_msg = 'Trying to connect to host ' + HOST + ' at port ' + '%(PORT)d' % vars() + '\n'
    msg(try_to_connect_msg)
    sock.connect(HOST, PORT)
    serv_data = get_serv_string()
    msg(serv_data)

def authenticate():
    if (not sock):
	start_connection()
    msg('CLIENT\n' + 'SET_LOGIN ' + nation + '\n')
    serv_data = serv_send_get('SET_LOGIN ' + nation + '\n')
    msg(serv_data)
    serv_data = serv_send_get('PASSWD ' + passwd + '\n')
    msg(serv_data)

def quit():
    print('Quitting; good bye...')
    msg('Quitting; good bye...\n')
    if (sock):
	sock.send('QUIT\n')
	sock.shutdown(2)
    main_frame.quit()
    sys.exit(0)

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

def prepare_widgets():
    global msg_win, main_frame, map_canvas, sect_canvas
    main_frame = Frame()
    main_frame.pack()

    top_frame = Frame(main_frame)
    top_frame.pack(side=TOP)
    Label(top_frame,
	  text='Dominion -- Python client -- '+nation).pack(side=LEFT)
    #serv_host_text = Text(top_frame)
    #serv_host_text.pack(side=LEFT)
    #serv_port_text = Text(top_frame)
    #serv_port_text.pack(side=RIGHT)
    #Button(control_win, text='play', command=play).pack(side = RIGHT)
    Button(top_frame, text='quit', command=quit).pack(side = RIGHT)
    Button(top_frame, text='authenticate',
	   command=authenticate).pack(side=RIGHT)

    mid_bot_frame = Frame(main_frame)
    mid_bot_frame.pack(side=BOTTOM)

    mid_frame = Frame(mid_bot_frame)
    mid_frame.pack(side=TOP)
    map_canvas = Canvas(mid_frame, width=mapW_height, height=mapW_width)
    map_canvas.pack(side=LEFT)
    sect_canvas = Canvas(mid_frame, width=140, height=140)
    sect_canvas.pack(side=RIGHT)

    bot_frame = Frame(mid_bot_frame)
    bot_frame.pack(side=BOTTOM)
    Label(bot_frame, text='messages').pack(side=TOP)
    #msg_win = Text(bot_frame, width=80, height=10, bd=3)
    msg_win = Text(bot_frame, height=5, bd=3)
    msg_win.pack(side=BOTTOM)
    

parse_options()
prepare_widgets()

map_canvas.create_rectangle(0, 0, mapW_width, mapW_height, fill='black')
map_canvas.create_rectangle(0, 0, 10, 10, fill='green')
map_canvas.create_rectangle(0, mapW_height - 10, 10, mapW_height, fill='blue')
map_canvas.create_rectangle(mapW_width-10, 0, mapW_width, 10, fill='yellow')
map_canvas.create_rectangle(mapW_width-10, mapW_height-10,
			    mapW_width, mapW_height, fill='orange')

sect_canvas.create_rectangle(0, 0, sectW_width, sectW_height, fill='orange')
#sect_canvas.create_rectangle(0, 0, 10, 10, fill='red')
#sect_canvas.create_rectangle(0, 100, 10, 110, fill='pink')
#sect_canvas.create_rectangle(100, 0, 110, 10, fill='red')
#sect_canvas.create_rectangle(100, 100, 110, 110, fill='orange')

main_frame.mainloop()
