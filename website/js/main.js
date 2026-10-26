let library = [];

function loadLibrary() {
    const response = fetch("./BookLog.txt");

    if (!response.ok) {
        throw Error("Could not load BookLog.txt")
    }

    const text = response.text();

    const lines = text.trim().split(/\r?\n/);

    const rows = lines.slice(1);

    const shelves = new Map();

    for (line of rows) {
        if (!line.trim()) {
            const [
                shelf, 
                title, 
                authors, 
                genre,
                ISBN, 
                price, 
                length, 
                narrator
            ] = line.split(",").map(value=> value.trim());
            }

            const book = {
                title,
                authors,
                genre,
                ISBN, 
                price: Number(price), 
                length: Number(length), 
                narrator};

                if (!shelves.has(shelf)) {
                    shelves.set(shelf, []);
                }
                shelves.get(shelf).push(book);
            }

        Library = Array.from(shelves, ([name, books]) => ([ 
            name, 
            books
        ]));

        renderLibrary();
        renderStats();
    

}

function renderLibrary() {
    const view = document.getElementById("Library");
    
}


loadLibrary();