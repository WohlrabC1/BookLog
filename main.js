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
    const response = await fetch("/BookLog/api/shelves");

    if (!response.ok) {
        throw new Error(
            `Library request failed: ${response.status}`
        );
    }

    const shelves = await response.json();

    if (!Array.isArray(shelves)) {
        throw new Error("Invalid library response");
    }
    return shelves;
}


function createElement(tag, text, className = "") {
    const element = document.createElement(tag);

    element.textContent = text;

    if (className) {
        element.className = className;
    }

    return element;
}

function getCover(isbn) {
    const img = document.createElement("img");
    img.src = `https://covers.openlibrary.org/b/ISBN/${isbn}-L.jpg`
    return img;

}
function renderLibrary(shelves, containerElement) {
    containerElement.innerHTML = "";

    if (shelves.length === 0) {
        containerElement.appendChild(
            createElement(
                "p",
                "Your library is waiting for its first shelves.",
                "empty-message"
            )
        );
        return;
    }

    const shelfContainer = document.createElement("div");
    shelfContainer.className = "shelf-container";

    shelves.forEach((shelf, index) => {
        const shelfCard = document.createElement("div");
        shelfCard.className = "shelf-card";

        const heading = createElement(
            "h3",
            shelf.name,
            "shelf-title"
        );

        shelfCard.appendChild(heading);

        const preview = document.createElement("div");
        preview.className = "shelf-preview";

        const colors = [
            "#A66F52",
            "#526B58",
            "#C49A68",
            "#777D91",
            "#9B776E",
            "#586C75"
        ];

        const previewCount = Math.min(shelf.books.length, 6);

        for (let i = 0; i < previewCount; i++) {
            const spine = document.createElement("div");
            spine.className = "book-spine";

            spine.style.backgroundColor =
                colors[(i + index) % colors.length];

            preview.appendChild(spine);
        }

        if (shelf.books.length === 0) {
            const empty = createElement(
                "span",
                "No books yet",
                "shelf-empty"
            );

            preview.appendChild(empty);
        }

        shelfCard.appendChild(preview);

        const count = createElement(
            "p",
            `${shelf.books.length} ${
                shelf.books.length === 1 ? "book" : "books"
            }`,
            "shelf-count"
        );

        shelfCard.appendChild(count);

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

function createBookCard(book, onClick) {
    const bookCard = document.createElement("article");
    bookCard.className = "book-card";

    // Book cover
    const coverContainer = document.createElement("div");
    coverContainer.className = "book-cover-container";

    const coverUrl = getCover(book.isbn);

    coverUrl.onerror = () => {
        coverUrl.replaceWith(
            createElement("div", "No Cover", "cover-placeholder")
        );
    };

    coverContainer.appendChild(coverUrl);

    /* } else {
         coverContainer.appendChild(
             createElement(
                 "div",
                 "No Cover",
                 "cover-placeholder"
             )
         );*/
    // }

    bookCard.appendChild(coverContainer);

    const bookInfo = document.createElement("div");
    bookInfo.className = "book-info";

    bookInfo.appendChild(
        createElement("h3", book.title || "Untitled")
    );

    const authors = Array.isArray(book.authors)
        ? book.authors.join(", ")
        : book.authors || "Unknown author";

    bookInfo.appendChild(
        createElement("p", authors, "book-author")
    );

    bookInfo.appendChild(
        createElement(
            "p",
            book.genre || "Uncategorized",
            "book-genre"
        )
    );

    const isAudio = book.type === "audiobook";

    bookInfo.appendChild(
        createElement(
            "span",
            isAudio ? "Audiobook" : "Print Book",
            isAudio ? "book-type audiobook" : "book-type"
        )
    );

    bookCard.appendChild(bookInfo);

    bookCard.addEventListener("click", () => {
        onClick();
    });

    return bookCard;
}

function renderBookDetails(book, onClick) {
    const detailsPage = document.getElementById("BookDetails");
    const detailsRoot = document.getElementById("book-details-root");
    const librarySection = document.querySelector(".library-section");

    if (!detailsPage || !detailsRoot || !librarySection) {
        return;
    }


    librarySection.style.display = "none";
    detailsPage.hidden = false;

    detailsRoot.innerHTML = "";

    const detailsLayout = document.createElement("div");
    detailsLayout.className = "book-details-layout";

    const coverContainer = document.createElement("div");
    coverContainer.className = "details-cover-container";

    const coverUrl = getCover(book.isbn);
    /* if (coverUrl) {
         const img = document.createElement("img");
         //img.src = coverUrl;
         //img.alt = `Cover of ${book.title}`;*/


    coverUrl.onerror = () => {
        coverUrl.replaceWith(
            createElement("div", "No Cover", "cover-placeholder")
        );
    };

    coverContainer.appendChild(coverUrl);
    /*} else {
        coverContainer.appendChild(
            createElement("div", "No Cover", "cover-placeholder")
        );
    }*/

    detailsLayout.appendChild(coverContainer);

    const info = document.createElement("div");
    info.className = "details-info";

    const authors = Array.isArray(book.authors)
        ? book.authors.join(", ")
        : book.authors || "Unknown author";

    const isAudio = book.type === "audiobook";

    info.appendChild(
        createElement(
            "span",
            isAudio ? "Audiobook" : "Print Book",
            isAudio ? "book-type audiobook" : "book-type"
        )
    );

    info.appendChild(
        createElement("h1", book.title || "Untitled")
    );

    info.appendChild(
        createElement("p", `By ${authors}`, "details-author")
    );

    const description = createElement(
        "p",
        book.description || "No description available.",
        "details-description"
    );

    info.appendChild(description);

    const metadata = document.createElement("div");
    metadata.className = "details-metadata";

    const addDetail = (label, value) => {
        if (value === undefined || value === null || value === "") {
            return;
        }

        const item = document.createElement("div");
        item.className = "metadata-item";

        item.appendChild(
            createElement("span", label, "metadata-label")
        );

        item.appendChild(
            createElement("span", String(value), "metadata-value")
        );

        metadata.appendChild(item);
    };

    addDetail("Genre", book.genre);
    addDetail("ISBN", book.isbn);
    addDetail("Length", book.lengthWithUnit);

    if (book.price !== undefined && book.price !== null) {
        const price = Number(book.price);

        addDetail(
            "Price",
            Number.isFinite(price) ? `$${price.toFixed(2)}` : book.price
        );
    }

    if (isAudio) {
        addDetail("Narrator", book.narrator);
    }

    info.appendChild(metadata);
    detailsLayout.appendChild(info);

    detailsRoot.appendChild(detailsLayout);

    document.getElementById("back-to-shelf").onclick = () => {
        detailsPage.hidden = true;
        librarySection.style.display = "block";
        onClick();
    };
}

function renderShelfView(
    shelfName,
    shelfBooks,
    containerElement,
    allShelves
)
{
    containerElement.innerHTML = "";

    const bookButton = createElement("button", "Add Book");
    const backButton = createElement(
        "button",
        "← Back to Shelves"
    );

    backButton.addEventListener("click", () => {
        renderLibrary(allShelves, containerElement);
    });

    containerElement.appendChild(backButton);

    containerElement.appendChild(
        createElement("h2", `Shelf: ${shelfName}`)
    );

    if (shelfBooks.length === 0) {
        containerElement.appendChild(
            createElement("p", "This shelf is empty.")
        );
        return;
    }

    const bookContainer = document.createElement("div");
    bookContainer.className = "book-container";

    shelfBooks.forEach(book => {
        bookContainer.appendChild(
            createBookCard(book, () => {
                renderBookDetails(book, () => {
                    renderShelfView(
                        shelfName,
                        shelfBooks,
                        containerElement,
                        allShelves
                    );
                });
            })
        );
    });
    containerElement.appendChild(bookContainer);
}


function renderStats(shelves) {
    const statsRoot = document.getElementById("stats-root");

    if (!statsRoot) return;

    statsRoot.innerHTML = "";

    const allBooks = shelves.flatMap(shelf => shelf.books);

    const totalBooks = allBooks.length;

    const totalAudioBooks = allBooks.filter(
        book => book.type === "audiobook"
    ).length;

    const totalRegularBooks = totalBooks - totalAudioBooks;

    const totalShelves = shelves.length;

    const stats = [
        ["Total Shelves", totalShelves],
        ["Total Books", totalBooks],
        ["Regular Books", totalRegularBooks],
        ["Audiobooks", totalAudioBooks]
    ];

    const statsContainer = document.createElement("div");
    statsContainer.className = "stats-container";

    stats.forEach(([label, value]) => {
        const statCard = document.createElement("div");
        statCard.className = "stat-card";

        statCard.appendChild(
            createElement("h3", label)
        );

        statCard.appendChild(
            createElement("p", value.toString())
        );

        statsContainer.appendChild(statCard);
    });

    statsRoot.appendChild(statsContainer);
}


async function init() {
    const root = document.getElementById("library-root");

    try {
        root.innerHTML = "<p>Loading library...</p>";

        const shelves = await loadLibrary();

        console.log("Shelves loaded:", shelves);

        renderLibrary(shelves, root);

        renderStats(shelves);

    } catch (error) {
        console.error("Library loading failed:", error);

        root.textContent =
            "Could not load your library. Make sure the Flask server is running.";
    }
}

init();

console.log("JavaScript loaded successfully!");
