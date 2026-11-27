import os
from http.server import SimpleHTTPRequestHandler, HTTPServer

class App(SimpleHTTPRequestHandler):
    def do_GET(self):
        self.send_response(200)
        self.send_header("Content-type", "text/html")
        self.end_headers()
        key = "Active" if os.environ.get("API_KEY") else "key not set"
        page = f"""
        <html><body style="font-family:sans-serif; padding:40px;">
        <h1>Sahaaya Assistance Platform</h1>
        <p>AI-powered multilingual assistance platform.</p>
        <p><b>API Status:</b> {key}</p>
        <input placeholder="Enter service needed..." style="padding:8px; width:250px;">
        <button style="padding:8px;">Search</button>
        </body></html>
        """
        self.wfile.write(page.encode())

HTTPServer(("0.0.0.0", 3000), App).serve_forever()
