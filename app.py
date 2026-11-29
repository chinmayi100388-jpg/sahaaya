import os
from http.server import BaseHTTPRequestHandler, HTTPServer
from urllib.parse import parse_qs
from html import escape

HTML = """
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Sahaaya | Find Any Professional</title>

<style>
* { box-sizing: border-box; }

body {
    margin: 0;
    font-family: Arial, sans-serif;
    background: #f4f5ff;
    color: #20234a;
}

header {
    background: linear-gradient(120deg,#20246b,#7046c9);
    color: white;
    padding: 25px 8%;
}

header h1 { font-size: 32px; margin: 0; }
header p { margin-bottom: 0; }

main {
    max-width: 950px;
    margin: 45px auto;
    padding: 20px;
}

.hero {
    text-align: center;
    padding: 35px 15px;
}

.hero h2 { font-size: 34px; }

.hero p {
    color: #666;
    font-size: 17px;
}

.search-box {
    background: white;
    padding: 25px;
    border-radius: 16px;
    box-shadow: 0 5px 20px #00000012;
}

input, select {
    padding: 14px;
    border: 1px solid #ddd;
    border-radius: 8px;
    font-size: 15px;
    width: 100%;
    margin: 8px 0;
}

button {
    background: #6546c7;
    color: white;
    padding: 13px 20px;
    border: none;
    border-radius: 8px;
    cursor: pointer;
    margin: 5px;
}

button:hover { background: #43309a; }

.categories {
    display: grid;
    grid-template-columns: repeat(auto-fit,minmax(140px,1fr));
    gap: 15px;
    margin-top: 30px;
}

.card {
    background: white;
    padding: 22px 10px;
    border-radius: 12px;
    text-align: center;
    box-shadow: 0 3px 12px #00000010;
}

#result {
    margin-top: 20px;
    padding: 15px;
    background: #eeeaff;
    border-radius: 10px;
}

footer {
    text-align: center;
    padding: 25px;
    color: #777;
}
</style>
</head>

<body>

<header>
<h1>SAHAAYA</h1>
<p>Find Any Professional. Just Speak.</p>
</header>

<main>

<section class="hero">
<h2>What service do you need?</h2>
<p>Find trusted professionals near you with the power of your voice.</p>
</section>

<section class="search-box">

<form method="POST" action="/">
<label>Choose your language</label>

<select name="language" id="language">
<option value="en">English</option>
<option value="hi">Hindi</option>
<option value="kn">Kannada</option>
<option value="te">Telugu</option>
<option value="ta">Tamil</option>
</select>

<label>Describe the service you need</label>

<input id="service" name="service"
placeholder="Example: I need a plumber">

<button type="submit">Search Professionals</button>

<button type="button" onclick="speak()">
🎤 Speak
</button>

</form>

<div id="result">
Search for a professional to get started.
</div>

</section>

<h2>Explore Services</h2>

<section class="categories">
<div class="card">🔧<br><b>Plumbers</b></div>
<div class="card">🎨<br><b>Artists</b></div>
<div class="card">🎬<br><b>Video Editors</b></div>
<div class="card">📷<br><b>Photographers</b></div>
<div class="card">💻<br><b>Engineers</b></div>
<div class="card">📊<br><b>Accountants</b></div>
<div class="card">🎤<br><b>Singers</b></div>
<div class="card">✍️<br><b>Content Creators</b></div>
</section>

</main>

<footer>
<p>SAHAAYA | Connecting People with Professionals</p>
<p>Multilingual Assistance Platform</p>
</footer>

<script>
function speak() {
    const Speech = window.SpeechRecognition ||
                   window.webkitSpeechRecognition;

    if (!Speech) {
        alert("Voice recognition is not supported in this browser.");
        return;
    }

    const recognition = new Speech();

    const languages = {
        en: "en-IN",
        hi: "hi-IN",
        kn: "kn-IN",
        te: "te-IN",
        ta: "ta-IN"
    };

    recognition.lang =
        languages[document.getElementById("language").value];

    recognition.onresult = function(event) {
        document.getElementById("service").value =
            event.results[0][0].transcript;
    };

    recognition.start();
}
</script>

</body>
</html>
"""

class App(BaseHTTPRequestHandler):

    def respond(self, message=""):
        page = HTML.replace(
            'Search for a professional to get started.',
            escape(message) if message else
            'Search for a professional to get started.'
        )

        self.send_response(200)
        self.send_header("Content-type", "text/html; charset=utf-8")
        self.end_headers()
        self.wfile.write(page.encode("utf-8"))

    def do_GET(self):
        self.respond()

    def do_POST(self):
        length = int(self.headers.get("Content-Length", 0))
        data = self.rfile.read(length).decode("utf-8")
        form = parse_qs(data)

        service = form.get("service", [""])[0].strip()

        if service:
            message = "Your request: " + service + \
                      " | Professional search demo is ready. " + \
                      "Real professional listings will be connected " + \
                      "through the backend."
        else:
            message = "Please enter a service you need."

        self.respond(message)


port = int(os.environ.get("PORT", 3000))

server = HTTPServer(("0.0.0.0", port), App)
print("Sahaaya server running on port", port)
server.serve_forever()
