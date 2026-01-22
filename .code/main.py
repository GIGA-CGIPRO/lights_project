from kivy.app import  App
from kivy.clock import Clock

from kivy.uix.boxlayout import BoxLayout
from kivy.uix.gridlayout import GridLayout

from kivy.uix.button import Button
from kivy.uix.textinput import TextInput
from kivy.uix.label import Label


import socket, threading as tr, time



androed = True

if androed == True:
	try:
		from jnius import autoclass
		PythonActivity = autoclass('org.kivy.android.PythonActivity')
		Context = autoclass('android.content.Context')
		WifiNetworkSpecifier = autoclass('android.net.wifi.WifiNetworkSpecifier')
		NetworkRequest = autoclass('android.net.NetworkRequest')
		ConnectivityManager = autoclass('android.net.ConnectivityManager')

		activity = PythonActivity.mActivity

		specifier = WifiNetworkSpecifier.Builder() \
		    .setSsid("Kazus_Lights") \
		    .setWpa2Passphrase("Kazus__6331..") \
		    .build()

		request = NetworkRequest.Builder() \
		    .addTransportType(NetworkCapabilities.TRANSPORT_WIFI) \
		    .setNetworkSpecifier(specifier) \
		    .build()

		connectivityManager = activity.getSystemService(Context.CONNECTIVITY_SERVICE)
		connectivityManager.requestNetwork(request, None)
	except Exception:
		pass



class main(App):
	def __init__(self):
		super().__init__()
		self.l1_state = Label(text= 'текущий статус',size_hint=(0.4,None))
		
		self.b = [Button(text='messure'),Button(text='lights off'),Button(text='lights on'),Button(text='mix off/on'),Button(text='end session'),BoxLayout(orientation='vertical')]
	
		
		self.b[0].bind(on_press=self.messure_cap)
		self.b[1].bind(on_press=self.Off)
		self.b[2].bind(on_press=self.On)
		self.b[3].bind(on_press=self.Mix)
		self.b[4].bind(on_press=self.Woff)
		
		self.tx1 = TextInput(multiline=False,hint_text='enter variable to change')
		self.tx2 = TextInput(multiline=False,hint_text='enter value of variable',input_filter='float')
		b1 = Button(text='apply')
		b1.bind(on_press=self.chahge_v)
		
		self.b[5].add_widget(self.tx1)
		self.b[5].add_widget(self.tx2)
		self.b[5].add_widget(b1)
		
		
		self.m1lay = BoxLayout(orientation='vertical')
		
		self.m2lay = GridLayout(rows=3,size_hint=(1,1.9))
		self.m3lay = Button(text="logs", background_color=(0,0,0,1))
		
		self.m3lay.bind(on_press=self.logs_check)
		
		
		
	def messure_cap(self,meta):

	    def w():
	        m = ''
	        Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'messuring...'))
	        i = 0

	        while m == '':
	            i += 1
	            try:
	                s = socket.socket()
	                s.settimeout(1)
	                s.connect(("192.168.4.1", 6331))
	                s.sendall(b"M\n")
	                lines = s.recv(1024).decode()

	                if lines != 's':
	                    m = ''
	                else:
	                    m = s.recv(1024).decode().replace('\n','')
	                    Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', f'status: battery charge: {m}%'))
	                    break

	                s.close()
	            except Exception:
	                pass

	            if i > 5:
	                m = 'not success'
	                Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'status: not success. (I)'))

	            time.sleep(0.2)

	    tr.Thread(target=w).start()

				
	def logs_check(self,meta):


		def w():
			m = ''
			Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'checking...'))
			i = 0
			
			while m == '':
				i += 1
				try:
					s = socket.socket()
					s.settimeout(1)
					s.connect(("192.168.4.1", 6331))
						
					s.sendall(b"LOG\n")
						
					
					m = s.recv(1024).decode()
					
					if m != 's':
						m = ''
					else:
						m = s.recv(4096).decode()
						
						f = open("lighting_esp_kazus.log","w")
						f.write(m)
						f.close()
						
						Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'status: success.'))
						Clock.schedule_once(lambda dt: setattr(meta, 'text', m))
					
					s.close()
				except Exception:
					pass
				if i > 5: 
					m = 'not succes'
					Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'status: not success.'))
		tr.Thread(target=w).start()

	def Off(self,meta):
		def w():
			m = ''
			Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'setting up'))
			i = 0
			
			while m == '':
				i += 1
				try:
					s = socket.socket()
					s.settimeout(1)
					s.connect(("192.168.4.1", 6331))
						
					s.sendall(b"OFF\n")
						
					
					m = s.recv(1024).decode()
					
					if m != 's':
						m = ''
					else:
						Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'status: success.'))
					
					
					s.close()
				except Exception:
					pass
				if i > 5: 
					m = 'not succes'
					Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'status: not success.'))
		tr.Thread(target=w).start()

	def On(self,meta):
		def w():
			m = ''
			Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'setting up'))
			i = 0
			
			while m == '':
				i += 1
				try:
					s = socket.socket()
					s.settimeout(1)
					s.connect(("192.168.4.1", 6331))
						
					s.sendall(b"ON\n")
						
					
					m = s.recv(1024).decode()
					
					if m != 's':
						m = ''
					else:
						Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'status: success.'))
					
					
					s.close()
				except Exception:
					pass
				if i > 5: 
					m = 'not succes'
					Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'status: not succes....'))
		tr.Thread(target=w).start()

	def Mix(self,meta):
		def w():
			m = ''
			Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'setting up'))
			i = 0
			
			while m == '':
				i += 1

				try:
					s = socket.socket()
					s.settimeout(1)
					s.connect(("192.168.4.1", 6331))
						
					s.sendall(b"MIX\n")
						
					
					m = s.recv(1024).decode()
					
					if m != 's':
						m = ''
					else:
						m = s.recv(1024).decode().replace('\n','')
						Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', f'mix: {m}'))

					
					
					s.close()
				except Exception:
					pass
				if i > 5: 
					m = 'not succes'
					Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'status: not succes......'))
		tr.Thread(target=w).start()

	def Woff(self,meta):
		def w():
			m = ''
			Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'setting up'))
			i = 0
			
			while m == '':
				i += 1
				try:
					s = socket.socket()
					s.settimeout(1)
					s.connect(("192.168.4.1", 6331))
						
					s.sendall(b"SOFF\n")
						
					
					m = s.recv(1024).decode()
					
					if m != 's':
						m = ''
					else:
						Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'status: success.'))
					
					
					s.close()
				except Exception:
					pass
				if i > 5: 
					m = 'not succes'
					Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'status: not succes...'))
		tr.Thread(target=w).start()

	def chahge_v(self,meta):
		def w():
			m = ''
			Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'setting up'))
			i = 0
			
			while m == '':
				i += 1

				try:
					s = socket.socket()
					s.settimeout(1)
					s.connect(("192.168.4.1", 6331))
						
					s.sendall(b"SET\n")
					
					s.sendall(f"{self.tx1.text}\n".encode())
					s.sendall(f"{self.tx2.text}\n".encode())
					
					
					
					m = s.recv(1024).decode()
					
					if m != 's':
						m = ''
					else:
						Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'status: success.'))
					
					
					s.close()
				except Exception:
					pass
				if i > 5: 
					m = 'not succes'
					Clock.schedule_once(lambda dt: setattr(self.l1_state, 'text', 'status: not succes.'))
		tr.Thread(target=w).start()
		
	def build(self):
		
		
		
		for i in range(len(self.b)):
			self.m2lay.add_widget(self.b[i])
		
		self.m1lay.add_widget(self.l1_state)
		
		self.m1lay.add_widget(self.m2lay)
		self.m1lay.add_widget(self.m3lay)
		return self.m1lay
	
if __name__ == '__main__':
	main().run()