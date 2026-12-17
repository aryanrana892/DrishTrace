import urllib.request
import json
import base64

def d(s):
    return base64.b64decode(s).decode('utf-8')

print("[*] Fetching 700+ verified OSINT websites...")

url = d("aHR0cHM6Ly9yYXcuZ2l0aHVidXNlcmNvbnRlbnQuY29tL1dlYkJyZWFjaGVyL1doYXRzTXlOYW1lL21haW4vd21uLWRhdGEuanNvbg==")
req = urllib.request.Request(url, headers={'User-Agent': 'Mozilla/5.0'})

sites_dict = {
    "Instagram": d("aHR0cHM6Ly93d3cuaW5zdGFncmFtLmNvbS8lcy8="),
    "Snapchat": d("aHR0cHM6Ly93d3cuc25hcGNoYXQuY29tL2FkZC8lcw=="),
    "GitHub": d("aHR0cHM6Ly9naXRodWIuY29tLyVz"),
    "Reddit": d("aHR0cHM6Ly93d3cucmVkZGl0LmNvbS91c2VyLyVz"),
    "Pinterest": d("aHR0cHM6Ly93d3cucGludGVyZXN0LmNvbS8lcy8="),
    "Medium": d("aHR0cHM6Ly9tZWRpdW0uY29tL0Alcw=="),
    "HackerOne": d("aHR0cHM6Ly9oYWNrZXJvbmUuY29tLyVz"),
    "TryHackMe": d("aHR0cHM6Ly90cnloYWNrbWUuY29tL3AvJXM=")
}

try:
    with urllib.request.urlopen(req, timeout=15) as response:
        data = json.loads(response.read().decode('utf-8'))
        for site in data.get("sites", []):
            if site.get("valid", True) and "{account}" in site.get("uri_check", ""):
                name = site["name"].replace("|", "-").strip()
                uri = site["uri_check"].replace("{account}", "%s").strip()
                if name not in sites_dict:
                    sites_dict[name] = uri
except Exception as e:
    print(f"[!] Network warning: {e}. Using built-in list.")

with open("sites.txt", "w", encoding="utf-8") as f:
    for name, uri in sites_dict.items():
        f.write(f"{name}|{uri}\n")

print(f"[+] Done! Saved {len(sites_dict)} verified websites (including Instagram & Snapchat) to sites.txt!")
