async function postData(url, form) {
  let formData = new FormData(form);
  let response = await fetch(url, { method: "POST", body: formData });
  return response.json();
}

document.getElementById("addBookForm").onsubmit = async (e) => {
  e.preventDefault();
  let data = await postData("/add_book", e.target);
  alert(data.message);
};

document.getElementById("searchForm").onsubmit = async (e) => {
  e.preventDefault();
  let data = await postData("/search_book", e.target);
  document.getElementById("searchResult").innerText = data.status === "success" ?
    `${data.book.title} by ${data.book.author} (${data.book.available ? "Available" : "Issued"})`
    : data.message;
};

document.getElementById("issueForm").onsubmit = async (e) => {
  e.preventDefault();
  let data = await postData("/issue_book", e.target);
  document.getElementById("issueResult").innerText = data.message;
};

document.getElementById("returnForm").onsubmit = async (e) => {
  e.preventDefault();
  let data = await postData("/return_book", e.target);
  document.getElementById("returnResult").innerText = data.message;
};

async function displayBooks() {
  let response = await fetch("/display_books");
  let books = await response.json();

  let table = document.getElementById("bookTable");
  table.innerHTML = "<tr><th>ID</th><th>Title</th><th>Author</th><th>Status</th></tr>";
  for (let id in books) {
    let b = books[id];
    let row = `<tr><td>${id}</td><td>${b.title}</td><td>${b.author}</td><td>${b.available ? "Available" : "Issued"}</td></tr>`;
    table.innerHTML += row;
  }
}
