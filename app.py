from http.server import BaseHTTPRequestHandler, HTTPServer
from urllib.parse import parse_qs, urlparse
from html import escape
import os


professionals = [
    {"name": "Ravi Kumar", "service": "Plumber",
     "city": "Bangalore", "price": "₹300 onwards"},
    {"name": "Ananya Rao", "service": "Artist",
     "city": "Bangalore", "price": "₹500 onwards"},
    {"name": "Arjun S", "service": "Video Editor",
     "city": "Mysore", "price": "₹800 onwards"},
    {"name": "Meena K", "service": "Accountant",
     "city": "Bangalore", "price": "₹600 onwards"},
    {"name": "Kiran M", "service": "Electrician",
     "city": "Bangalore", "price": "₹250 onwards"}
]

class App(BaseHTTPRequestHandler):

    def do_GET(self):
        params = parse_qs(urlparse(self.path).query)
        query = params.get("service", [""])[0].strip()
        query = query[:80]

        results = [
            p for p in professionals
            if query.lower() in (
                p["service"] + " " + p["city"]
            ).lower()
        ] if query else []

        cards = ""

        for p in results:
            cards += f"""
            <div class="card">
                <h3>{escape(p['name'])}</h3>
                <p>{escape(p['service'])}</p>
                <p>📍 {escape(p['city'])}</p>
                <b>{escape(p['price'])}</b>
                <p>✓ Sample professional profile</p>
            </div>
            """

        if query and not results:
            cards = "<p>No matching demo profiles found.</p>"

        status = "Configured" if os.environ.get(
            "API_KEY") else "Demo Mode - API not connected"

        page = f"""
        <!DOCTYPE html>
        <html>
        <head>
        <title>Sahaaya</title>
        <meta name="viewport" content="width=device-width, initial-scale=1">
        <style>
        body {{
            margin: 0;
            font-family: Arial, sans-serif;
            background: #f3f4ff;
            color: #222;
        }}
        header {{
            background: linear-gradient(120deg,#25256d,#6555c8);
            color: white;
            padding: 35px 20px;
            text-align: center;
        }}
        header h1 {{font-size: 38px;}}
        .container {{
            max-width: 850px;
            margin: 30px auto;
            padding: 20px;
        }}
        .search {{
            background: white;
            padding: 25px;
            border-radius: 15px;
            box-shadow: 0 3px 15px #ddd;
        }}
        input, select, button {{
            padding: 13px;
            margin: 7px 0;
            border-radius: 7px;
            border: 1px solid #ccc;
            width: 100%;
            box-sizing: border-box;
        }}
        button {{
            background: #5145b8;
            color: white;
            border: none;
            cursor: pointer;
            font-weight: bold;
        }}
        .card {{
            background: white;
            padding: 20px;
            margin: 15px 0;
            border-radius: 12px;
            border-left: 5px solid #6555c8;
        }}
        footer {{
            text-align: center;
            padding: 25px;
            color: #666;
        }}
        </style>
        </head>
        <body>
        <header>
            <h1>SAHAAYA</h1>
            <h3>Find Any Professional. Just Speak.</h3>
            <p>Connecting people with skilled professionals.</p>
        </header>

        <div class="container">
            <div class="search">
                <h2>Find Your Professional</h2>
                <form method="GET">
                    <input name="service"
                    placeholder="Try plumber, artist, Bangalore..."
                    value="{escape(query, quote=True)}">

                    <select name="language">
                        <option>English</option>
                        <option>Hindi</option>
                        <option>Kannada</option>
                        <option>Telugu</option>
                        <option>Tamil</option>
                    </select>

                    <button type="submit">Search Professionals</button>
                </form>
            </div>

            <h2>Available Demo Profiles</h2>
            {cards}

            <h3>Platform Status</h3>
            <p>{status}</p>
        </div>

        <footer>
            SAHAAYA | Making Professional Services Accessible
        </footer>
        </body>
        </html>
        """

        self.send_response(200)
        self.send_header("Content-Type", "text/html; charset=utf-8")
        self.end_headers()
        self.wfile.write(page.encode("utf-8"))

print("Sahaaya server running at http://localhost:3000")

HTTPServer(("0.0.0.0", 3000), App).serve_forever()
