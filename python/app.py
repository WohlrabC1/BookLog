from flask import Flask, jsonify, send_from_directory, request
from pathlib import Path
import csv


app = Flask(__name__)

PROJECT_DIR = Path(__file__).resolve().parent.parent
WEBSITE_DIR = PROJECT_DIR / "website"
BOOKLOG_FILE = PROJECT_DIR / "data" / "BookLog.txt"


def load_booklog():
    """Read shelves and books from the existing C++ BookLog file."""

    shelves = {}

    if not BOOKLOG_FILE.exists():
        raise FileNotFoundError(
            f"BookLog file not found: {BOOKLOG_FILE}"
        )

    with open(BOOKLOG_FILE, "r", encoding="utf-8") as file:

        next(file, None)

        for line_number, line in enumerate(file, start=2):

            line = line.strip()

            if not line:
                continue

            fields = line.split(",")

            if len(fields) != 8:
                raise ValueError(
                    f"Invalid data on line {line_number}"
                )

            shelf_name = fields[0].strip()
            title = fields[1].strip()

    
            author_string = fields[2].strip()
            author_string = author_string.strip("{}")

            authors = [
                author.strip()
                for author in author_string.split("/")
                if author.strip()
            ]

            genre = fields[3].strip()
            isbn = fields[4].strip()
            price = float(fields[5].strip())
            length = int(fields[6].strip())
            narrator = fields[7].strip()

            is_audio = narrator.lower() != "none"

            book = {
                "title": title,
                "authors": authors,
                "genre": genre,
                "isbn": isbn,
                "price": price,
                "length": length,
                "lengthWithUnit": (
                    f"{length} minutes"
                    if is_audio
                    else f"{length} pages"
                ),
                "type": (
                    "audiobook"
                    if is_audio
                    else "book"
                ),
                "narrator": narrator if is_audio else None
            }

            if shelf_name not in shelves:
                shelves[shelf_name] = {
                    "name": shelf_name,
                    "books": []
                }

            shelves[shelf_name]["books"].append(book)

    return list(shelves.values())


@app.route("/BookLog/")
@app.route("/BookLog/index.html")
@app.route("/index.html")
@app.route("/")
def home():
    return send_from_directory(WEBSITE_DIR, "index.html")


@app.route("/BookLog/api/health")
@app.route("/api/health")
def health():
    return jsonify({
        "status": "running",
        "application": "BookLog API"
    })


@app.route("/BookLog/api/shelves")
@app.route("/api/shelves")
def get_shelves():
    try:
        shelves = load_booklog()
        return jsonify(shelves)

    except Exception as error:
        app.logger.exception("Unable to load BookLog")
        return jsonify({
            "error": str(error)
        }), 500

@app.route("/BookLog/<path:filename>")
@app.route("/<path:filename>")
def website_files(filename):
    return send_from_directory(WEBSITE_DIR, filename)
