from flask import Flask, render_template, request, jsonify

app = Flask(__name__)

# ----- Data Structures -----
library = {}   # book_id -> {title, author, available}
issue_queue = {}  # book_id -> list of student names (queue)

# ----- Routes -----

@app.route("/")
def index():
    return render_template("index.html")

@app.route("/add_book", methods=["POST"])
def add_book():
    book_id = request.form["id"]
    title = request.form["title"]
    author = request.form["author"]

    if book_id in library:
        return jsonify({"status": "error", "message": "Book already exists"})
    
    library[book_id] = {"title": title, "author": author, "available": True}
    return jsonify({"status": "success", "message": f"Book '{title}' added"})

@app.route("/search_book", methods=["POST"])
def search_book():
    book_id = request.form["id"]
    if book_id not in library:
        return jsonify({"status": "error", "message": "Book not found"})
    return jsonify({"status": "success", "book": library[book_id]})

@app.route("/issue_book", methods=["POST"])
def issue_book():
    book_id = request.form["id"]
    student = request.form["student"]

    if book_id not in library:
        return jsonify({"status": "error", "message": "Book not found"})
    
    if library[book_id]["available"]:
        library[book_id]["available"] = False
        return jsonify({"status": "success", "message": f"Book issued to {student}"})
    else:
        issue_queue.setdefault(book_id, []).append(student)
        return jsonify({"status": "pending", "message": f"{student} added to waitlist"})

@app.route("/return_book", methods=["POST"])
def return_book():
    book_id = request.form["id"]

    if book_id not in library:
        return jsonify({"status": "error", "message": "Book not found"})
    
    if book_id in issue_queue and issue_queue[book_id]:
        next_student = issue_queue[book_id].pop(0)
        return jsonify({"status": "success", "message": f"Book re-issued to {next_student}"})
    else:
        library[book_id]["available"] = True
        return jsonify({"status": "success", "message": "Book returned successfully"})

@app.route("/display_books", methods=["GET"])
def display_books():
    return jsonify(library)

if __name__ == "__main__":
    app.run(debug=True)
