#! /usr/bin/env python
from Tkinter import *
from ScrolledText import ScrolledText
from socket import *
import string 
import sys

# set some global variables, until I learn better how to do
# this in python (maybe via modules)
SERVER_OUTPUT_TERMINATOR = ("#SERVER_OUTPUT_COMPLETE\n")
game_host = 'localhost'
#game_host = 'unive.physics.sunysb.edu'
game_port = 8980
sock = None

# current user data
#nation = 'dude, give a nation name!'
nation = 'Obelix'
passwd = 'dummy_passwd'
ptlist = None
currentX = 0
currentY = 0

# world parameters
world_size = [40, 40]			# bogus; server will soon tell us size
nation_dict = {}

# constants that refer to how we draw the screen
map_quantumX = 10
map_quantumY = 10

# window stuff
main_frame = None
map_canvas = None
sect_label = None

sectW_height = 120
sectW_width = 120
sect_canvas = None



def __MAIN__():
  parse_options()
  prepare_widgets()

  map_canvas.configure(background='black')


  sect_canvas.configure(background='orange')
  #sect_canvas.create_rectangle(sectW_width-10, sectW_height-10,
  #			     sectW_width, sectW_height, fill='red')

  main_frame.mainloop()


# simple utility functions used to compute the desired canvas size
def mapW_height():
  return world_size[1]*map_quantumY
def mapW_width():
  return world_size[0]*map_quantumX

def draw_map_sect(x, y, color):
  """draws a rectangle for the given sector on the map"""
  (mapx, mapy) = rel_point2map_coord(x, y)
  map_canvas.create_rectangle(mapx*map_quantumX, mapy*map_quantumY,
                              (mapx+1)*map_quantumX, (mapy+1)*map_quantumY,
                              fill=color)

def represent_map(x, y):
  """update the entire map -- x, y is the currently shown sector"""
  for i in range(world_size[0]):
    for j in range(world_size[1]):
      draw_sector(i, j)
  ## at the end we represent the current one so it stays visible
  represent_sector(x, y)
##   draw_map_sect(x, y, 'red')

def represent_sector(x, y):
  """ask for the sector info and display it"""
  serv_data = serv_send_get("GET_SECTOR_INFO %s %d %d\n"
                            % (nation, x, y))
  msg(serv_data)
  sect_info_lines = string.split(serv_data, '\n')
  sect_info = {}                        # a dictionary for all the results
  sect_label_text = 'Sector Info\n'
  for line in sect_info_lines:
    if len(line) > 0 and line[0] != '#':
      words = string.split(line)
      try:
        sect_info[words[0]] = int(words[1])
      except ValueError:
        sect_info[words[0]] = words[1]
      sect_label_text += (line + '\n')
  sect_label.configure(text=sect_label_text)
  global water_image, land_image, marsh_image
  altitude = sect_info['SECTOR_INFO_ALTITUDE:']
  owner = sect_info['SECTOR_INFO_OWNER_NAME:']

  # show different colors depending on ownership and
  # current cursor position
  draw_sector(x, y)

  # show different images depending on altitude
  if altitude > 0:
    sect_image = sect_image_land
  elif altitude == 0:
    sect_image = sect_image_marsh
  else:
    sect_image = sect_image_water
  sect_canvas.create_image(0, 0, image=sect_image,
                           anchor=NW, tag="image")

def draw_sector(x, y):
  """draw appropriate coloring on the map ane sector
  canvas for this sector; this does not draw any of the
  other widgets"""
  serv_data = serv_send_get("GET_SECTOR_INFO %s %d %d\n"
                            % (nation, x, y))
  sect_info_lines = string.split(serv_data, '\n')
  sect_info = {}                        # a dictionary for all the results
  sect_label_text = 'Sector Info\n'
  for line in sect_info_lines:
    if len(line) > 0 and line[0] != '#':
      words = string.split(line)
      try:
        sect_info[words[0]] = int(words[1])
      except ValueError:
        sect_info[words[0]] = words[1]
  owner = sect_info['SECTOR_INFO_OWNER_NAME:']

  # show different colors depending on ownership and
  # current cursor position
  if owner == 'Gamemaster':
    owner = 'unowned'

  if x == currentX and y == currentY:
    draw_map_sect(x, y, 'red')
  elif owner == nation:
    draw_map_sect(x, y, 'purple')
  elif owner == 'unowned':
    draw_map_sect(x, y, 'black')
  else:
    draw_map_sect(x, y, 'blue')

def parse_options():
  global nation
  if (len(sys.argv) > 1):
    nation = sys.argv[1]

def get_serv_string_experimental():
  """get_serv_string() reads data from the server until the server
  returns (at the end of its text) the characters 'OK\n'."""
  serv_data = ''
  new_serv_data = sock.recv(1024)
  serv_data += new_serv_data
  sock.setblocking(False)
  while len(new_serv_data) > 0:
    try:
      new_serv_data = sock.recv(1024)
      serv_data += new_serv_data
    except:
      print 'exception on sock.recv(1024)'
      new_serv_data = ''
  sock.setblocking(True)
  print '#### FINAL serv_data START'
  print serv_data
  print '#### FINAL serv_data END'
  return serv_data

def get_serv_string():
  """get_serv_string() reads data from the server until the
  server returns (at the end of its text) the terminator string."""
  serv_data = sock.recv(1024)
  while 1:
    if (len(serv_data) > 3):
      if (serv_data[-len(SERVER_OUTPUT_TERMINATOR):]
          == SERVER_OUTPUT_TERMINATOR):
        break
    serv_data = serv_data + sock.recv(1024)
  return serv_data

def serv_send_get(str):
  """serv_send_get() sends a string to the server and receives the data
  back; the received data is returned"""
  # first flush any trailing input
  sock.setblocking(False)
  remaining_input = 'no_remaining_input'
  try:
    remaining_input = sock.recv(1024)
  except:
    pass
  sock.setblocking(True)
  serv_data = 'serv_send_get() nothing yet'
  sock.send(str)
  serv_data = get_serv_string()
      
  return serv_data

def serv_get():
  serv_data = sock.recv(1024)
  return serv_data

def msg(text):
  """put a message into the message window"""
  msg_win.insert('end', 'SERVER:\n')
  msg_win.insert('end', text)
  # now make sure that the last part of the text is visible
  msg_win.see('end')

def start_connection():
  global sock, game_host, game_port
  #game_port = 4430
  #game_host = 'papageno.lanl.gov'
  print game_port, game_host
  sock = socket(AF_INET, SOCK_STREAM)
  try_to_connect_msg = ('Trying to connect to host %s at port %d\n'
                        % (game_host, game_port))
  msg(try_to_connect_msg)
  sock.connect((game_host, game_port))

def authenticate():
  if (not sock):
    start_connection()
##   msg('CLIENT\n' + 'SET_LOGIN ' + nation + '\n')
  serv_data = serv_send_get('')
  while string.find(serv_data, 'login:') == -1:
    serv_data = serv_send_get('')
  msg(nation + '\n')
  serv_data = serv_send_get(nation + '\n')
  msg(serv_data)
##   serv_data = serv_send_get('PASSWD ' + passwd + '\n')
##   msg(serv_data)
##   serv_data = serv_get()
##   msg(serv_data)

def get_world_info():
  global nation_list, world_size
  # get the nation list from the server
  serv_data = serv_send_get('GET_NATIONS_LIST\n')
  msg(serv_data)
  nation_dict = {}
  for line in string.split(serv_data, '\n'):
    if len(line) > 0 and line[0] != '#':
      line_words = string.split(line)
      # third word is the nation name
      name = line_words[2]
      id = int(line_words[1])
      nation_dict[name] = {}
      nation_dict[name]['id'] = id
  #del nation_list[len(nation_list)-1]
##   print 'nation dict is'
##   print nation_dict

  # get the world dimensions from the server
  serv_data = serv_send_get('GET_WORLD_SIZE\n')
  msg(serv_data)
  serv_data = string.strip(serv_data)
  serv_lines = string.split(serv_data, '\n')
  world_size = map(string.atoi, string.split(serv_lines[0])[1:])

  # now resize the map canvas
  map_canvas.configure(height=mapW_height(), width=mapW_width())

def get_my_nation_info():
  """ask the server for all the information we are allowed to
  know about our nation"""
  global ptlist
  serv_data = serv_send_get('GET_POINT_LIST %s\n' % nation)
  msg(serv_data)
  str_ptlist = string.split(string.strip(serv_data), '\n')
  #del str_ptlist[len(str_ptlist)-1]
  #del str_ptlist[0]
  # now convert the list of strings to a list of [x, y] pairs
  ptlist = []
  for line in str_ptlist:
    line_words = string.split(line, ' ')
    if line_words[0] == 'SECTOR_RELATIVE:':
      ptlist.append(map(string.atoi, line_words[1:]))

def get_my_nation_info_old():
  global ptlist
  serv_data = serv_send_get('GET_POINT_LIST\n')
  msg(serv_data)
  str_ptlist = string.split(string.strip(serv_data), '\n')
  del str_ptlist[len(str_ptlist)-1]
  del str_ptlist[0]
  # now convert the list of strings to a list of [x, y] pairs
  ptlist = []
  for line in str_ptlist:
    ptlist.append(map(string.atoi, string.split(line, ' ')))

def rel_point2map_coord(x, y):
  """transforms relative coordinates to a point on the map"""
  map_coords = (world_size[0]/2 + x, world_size[1]/2 + y)
  map_coords = renormalize(map_coords[0], map_coords[1])
##   print 'rel_point (%d, %d) -> map_coord (%d, %d)' \
##         % (x, y, map_coords[0], map_coords[1])
  return map_coords

def highlight_points():
  for pt in ptlist:
    draw_map_sect(pt[0], pt[1], 'purple')

def play():
  authenticate()
  get_world_info()
  get_my_nation_info()
  highlight_points()
  represent_map(currentX, currentY)

def quit():
  msg('Quitting; good bye...\n')
  if (sock):
    sock.send('QUIT\n')
    sock.shutdown(2)
  main_frame.quit()
  sys.exit(0)

def up():
  global currentX, currentY
  prev = (currentX, currentY)
##   currentY = (currentY - 1 + world_size[1]) % world_size[1]
  currentY = (currentY - 1);
  (currentX, currentY) = renormalize(currentX, currentY)
  represent_sector(currentX, currentY)
  represent_sector(prev[0], prev[1])

def down():
  global currentX, currentY
  prev = (currentX, currentY)
##   currentY = (currentY + 1) % world_size[1]
  currentY = (currentY + 1)
  (currentX, currentY) = renormalize(currentX, currentY)
  represent_sector(currentX, currentY)
  represent_sector(prev[0], prev[1])

def right():
  global currentX, currentY
  prev = (currentX, currentY)
##   currentX = (currentX + 1) % world_size[0]
  currentX = (currentX + 1)
  (currentX, currentY) = renormalize(currentX, currentY)
  represent_sector(currentX, currentY)
  represent_sector(prev[0], prev[1])

def left():
  global currentX, currentY
  prev = (currentX, currentY)
##   currentX = (currentX - 1 + world_size[0]) % world_size[0]
  currentX = (currentX - 1)
  (currentX, currentY) = renormalize(currentX, currentY)
  represent_sector(currentX, currentY)
  represent_sector(prev[0], prev[1])

def renormalize(x, y):
  """returns x and y renormalized for the world's topology (which
  is a torus)"""
  x = (x + world_size[0]) % world_size[0]
  y = (y + world_size[1]) % world_size[1]
  return (x, y)

def prepare_widgets():
  global msg_win, main_frame, map_canvas
  global sect_canvas, sect_label
  global sect_image_water, sect_image_land, sect_image_marsh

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
  Button(top_frame, text='play',
         command=play).pack(side=RIGHT)

  mid_bot_frame = Frame(main_frame)
  mid_bot_frame.pack(side=BOTTOM)

  mid_frame = Frame(mid_bot_frame)
  mid_frame.pack(side=TOP)
  map_canvas = Canvas(mid_frame, width=mapW_height(), height=mapW_width(),
                      relief='raised')
  map_canvas.pack(side=LEFT)

  # now set up a frame for the sector-related widgets
  sect_frame = Frame(mid_frame)
  sect_frame.pack(side=RIGHT)
  sect_canvas = Canvas(sect_frame, width=sectW_width, height=sectW_height)
  sect_canvas.pack(side=TOP)

  sect_label = Label(sect_frame)
  sect_label.pack(side=BOTTOM)

  arrow_frame = Frame(sect_frame)
  arrow_frame.pack(side=BOTTOM)
#    Button(sect_frame, bitmap='/usr/X11R6/include/X11/bitmaps/Up',
#    Button(sect_frame, bitmap='/usr/X11R6/include/X11/bitmaps/Left',
#    Button(sect_frame, bitmap='/usr/X11R6/include/X11/bitmaps/Right',
#    Button(sect_frame, bitmap='/usr/X11R6/include/X11/bitmaps/Down',
  Button(sect_frame, bitmap="@/usr/X11R6/include/X11/bitmaps/Up",
         command=up).pack(side=BOTTOM)
  Button(arrow_frame, bitmap="@/usr/X11R6/include/X11/bitmaps/Left",
         command=left).pack(side=LEFT)
  Button(arrow_frame, bitmap="@/usr/X11R6/include/X11/bitmaps/Down",
         command=down).pack(side=LEFT)
  Button(arrow_frame, bitmap="@/usr/X11R6/include/X11/bitmaps/Right",
         command=right).pack(side=LEFT)

  bot_frame = Frame(mid_bot_frame)
  bot_frame.pack(side=BOTTOM)
  Label(bot_frame, text='server log').pack(side=TOP)
  msg_win = Text(bot_frame, width=80, height=5, bd=3)
  msg_win.pack(side=BOTTOM)

  # now prepare the images
  sect_image_water = PhotoImage(file='water.gif')
  sect_image_land = PhotoImage(file='savannah.gif')
  sect_image_marsh = PhotoImage(file='marsh.gif')


## now run the main function
__MAIN__()
