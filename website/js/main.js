
function openTab(event, tabName) {
    document.querySelectorAll(".tabcontent").forEach(tab => {
        tab.style.display = "none";
    });

    document.querySelectorAll(".tablinks").forEach(button => {
        button.classList.remove("active");
    });

    document.getElementById(tabName).style.display = "block";
    event.currentTarget.classList.add("active");
}

async function loadLibrary() {
    const response = await fetch("../data/BookLog.txt");

    if (!response.ok) {
        throw new Error("Could not load BookLog.txt");
    }

    const text = await response.text();
    const lines = text.trim().split(/\r?\n/);
    const rows = lines.slice(1);

    const shelves = new Map();

    for (const line of rows) {
        if (!line.trim()) continue;

        const [
            shelf,
            title,
            authors,
            genre,
            ISBN,
            price,
            length,
            narrator
        ] = line.split(",").map(value => value.trim());

        const book = {
            shelf,
            title,
            authors,
            genre,
            ISBN,
            price: Number(price),
            length: Number(length),
            narrator
        };

        if (!shelves.has(shelf)) {
            shelves.set(shelf, []);
        }

        shelves.get(shelf).push(book);
    }

    return Array.from(shelves, ([name, books]) => ({
        name,
        books
    }));
}


function renderLibrary(shelves, containerElement) {
    containerElement.innerHTML = "";

    const shelfContainer = document.createElement("div");
    shelfContainer.className = "shelf-container";

    shelves.forEach(shelf => {
        const shelfCard = document.createElement("div");

        shelfCard.innerHTML = `
            <h3>${shelf.name}</h3>
            <p>${shelf.books.length} books</p>
        `;

        shelfCard.style.cursor = "pointer";

        shelfCard.addEventListener("click", () => {
            renderShelfView(
                shelf.name,
                shelf.books,
                containerElement,
                shelves
            );
        });

        shelfContainer.appendChild(shelfCard);
    });

    containerElement.appendChild(shelfContainer);
}

function renderShelfView(shelfName, shelfBooks, containerElement, allShelves) {
    containerElement.innerHTML = `
        <button id="back-btn">← Back to All Shelves</button>
        <h2>Shelf: ${shelfName}</h2>
        <ul>
            ${shelfBooks.map(book =>
                `<li>${book.title} — ${book.authors}</li>`
            ).join("")}
        </ul>
    `;

    document.getElementById("back-btn").addEventListener("click", () => {
        renderLibrary(allShelves, containerElement);
    });
}

async function init() {
    const root = document.getElementById("library-root");

    try {
        root.innerHTML = "<p>Loading library...</p>";

        const shelves = await loadLibrary();

        console.log("Shelves loaded:", shelves);

        renderLibrary(shelves, root);

    } catch (error) {
        console.error("Library loading failed:", error);
        root.innerHTML = "<p>Could not load your library.</p>";
    }
}

init();

console.log("JavaScript loaded successfully!");