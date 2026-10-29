let library = [];

async function loadLibrary() {
    const response = await fetch("./BookLog.txt");

    if (!response.ok) {
        throw new Error("Could not load BookLog.txt")
    }

    const text = await response.text();

    const lines = text.trim().split(/\r?\n/);

    const rows = lines.slice(1);

    const shelves = new Map();

    for (line of rows) {
        if (line.trim()) {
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

        return Array.from(shelves, ([name, books]) => ([ 
            name, 
            books
        ]));

    

}

function openTab(event, tabName) {
    console.log("Opening tab:", tabName);
    const tabContents = document.querySelectorAll(".tabcontent");

    tabContents.forEach(tab => {
        tab.style.display = "none";
    });

    const tabLinks = document.querySelectorAll(".tablinks");

    tabLinks.forEach(button => {
        button.classList.remove("active");

    });

    document.getElementById(tabName).style.display = "block";

    event.currentTarget.classList.add("active");
}
function renderLibrary(books, containerElement) {
    containerElement.innerHTML = '';

    const shelfContainer = document.createElement('div');
    shelfContainer.className = 'shelf-container';

    shelves.forEach(shelf => {
        const shelfCard = document.createElement('div');

        shelfCard.innerHTML = `
            <h3>${shelf.name}<h3>
            <p>${shelf.books.length} books</p>
        `;

        shelfCard.style.cursor = 'pointer';

        shelfCard.addEventListener('click', () => {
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

function renderShelfView(shelfName, shelfBooks, containerElement, allBooks) {
    containerElement.innerHTML = `
    <button id="back-btn">← Back to All Shelves</button>
    <h2>Shelf: ${shelfName}</h2>
    <ul>${shelfBooks.map(book => `<li>${book.title}</li>`).join('')}</ul> 
    ;`

    document.getElementById('back-btn').addEventListener('click', () => {
    renderLibrary(allBooks, containerElement);
  });
}

async function init() {
  const root = document.getElementById('library-root');
  root.innerHTML = "<p>Loading your library...</p>";

  try {
    const books = await loadLibrary();
    renderLibrary(shelves, root);   
  }

  catch (error) {
    console.error(error);
    root.innerHTML = "<p>Could not load your library.<p>";
  }

}

init();