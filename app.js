document.addEventListener('DOMContentLoaded', () => {
  const STORAGE_KEY = 'shelf_library_data';
  const defaultBooks = [
    { bookId: 101, title: 'Systems Programming in C', author: 'R. K. Sterling', category: 'Computer Science', totalCopies: 5, availableCopies: 5, shelfLocation: 'CS-A1' },
    { bookId: 102, title: 'Modern Software Engineering', author: 'E. H. Vance', category: 'Software Eng', totalCopies: 4, availableCopies: 3, shelfLocation: 'SE-B2' },
    { bookId: 103, title: 'Enterprise System Design', author: 'M. J. Reynolds', category: 'Software Eng', totalCopies: 3, availableCopies: 2, shelfLocation: 'SE-C1' },
    { bookId: 104, title: 'Computation & Complexity', author: 'A. S. Thorne', category: 'Computer Science', totalCopies: 2, availableCopies: 2, shelfLocation: 'CS-D4' },
    { bookId: 105, title: 'Algorithmic Analysis & Logic', author: 'C. D. Bradley', category: 'Algorithms', totalCopies: 6, availableCopies: 4, shelfLocation: 'AL-A3' }
  ];

  let books = JSON.parse(localStorage.getItem(STORAGE_KEY)) || defaultBooks;

  // DOM Elements
  const catalogBody = document.getElementById('catalogBody');
  const searchInput = document.getElementById('searchInput');
  const totalTitlesEl = document.getElementById('totalTitles');
  const totalCopiesEl = document.getElementById('totalCopies');
  const availableCopiesEl = document.getElementById('availableCopies');
  const issuedCopiesEl = document.getElementById('issuedCopies');
  const activityList = document.getElementById('activityList');

  // Modals
  const addModal = document.getElementById('addModal');
  const addBookBtn = document.getElementById('addBookBtn');
  const closeAddModal = document.getElementById('closeAddModal');
  const addBookForm = document.getElementById('addBookForm');

  const issueModal = document.getElementById('issueModal');
  const closeIssueModal = document.getElementById('closeIssueModal');
  const issueForm = document.getElementById('issueForm');
  const issueBookIdInput = document.getElementById('issueBookId');
  const issueBookTitleText = document.getElementById('issueBookTitleText');

  const resetDataBtn = document.getElementById('resetDataBtn');

  function save() {
    localStorage.setItem(STORAGE_KEY, JSON.stringify(books));
    render();
  }

  function logActivity(text) {
    const time = new Date().toLocaleTimeString();
    const li = document.createElement('li');
    li.className = 'log-item';
    li.textContent = `[${time}] ${text}`;
    activityList.prepend(li);
  }

  function render(query = '') {
    const q = query.toLowerCase().trim();
    const filtered = books.filter(b => 
      b.title.toLowerCase().includes(q) ||
      b.author.toLowerCase().includes(q) ||
      b.category.toLowerCase().includes(q) ||
      b.bookId.toString().includes(q)
    );

    catalogBody.innerHTML = '';
    filtered.forEach(b => {
      const tr = document.createElement('tr');
      const isAvailable = b.availableCopies > 0;
      const canReturn = b.availableCopies < b.totalCopies;

      tr.innerHTML = `
        <td><strong>#${b.bookId}</strong></td>
        <td>${b.title}</td>
        <td>${b.author}</td>
        <td>${b.category}</td>
        <td>${b.totalCopies}</td>
        <td>
          <span class="badge-status ${isAvailable ? 'badge-available' : 'badge-empty'}">
            ${b.availableCopies} available
          </span>
        </td>
        <td><code>${b.shelfLocation}</code></td>
        <td>
          <div class="action-group">
            <button class="btn btn-sm btn-outline issue-btn" data-id="${b.bookId}" ${!isAvailable ? 'disabled' : ''}>Issue</button>
            <button class="btn btn-sm btn-outline return-btn" data-id="${b.bookId}" ${!canReturn ? 'disabled' : ''}>Return</button>
          </div>
        </td>
      `;
      catalogBody.appendChild(tr);
    });

    // Update KPIs
    const totalTitles = books.length;
    const totalCopies = books.reduce((acc, b) => acc + b.totalCopies, 0);
    const available = books.reduce((acc, b) => acc + b.availableCopies, 0);
    const issued = totalCopies - available;

    totalTitlesEl.textContent = totalTitles;
    totalCopiesEl.textContent = totalCopies;
    availableCopiesEl.textContent = available;
    issuedCopiesEl.textContent = issued;
  }

  // Search
  searchInput.addEventListener('input', (e) => {
    render(e.target.value);
  });

  // Open / Close Modals
  addBookBtn.addEventListener('click', () => {
    addModal.classList.add('active');
  });
  closeAddModal.addEventListener('click', () => {
    addModal.classList.remove('active');
  });

  closeIssueModal.addEventListener('click', () => {
    issueModal.classList.remove('active');
  });

  // Add Book
  addBookForm.addEventListener('submit', (e) => {
    e.preventDefault();
    const id = parseInt(document.getElementById('bookId').value, 10);
    const title = document.getElementById('bookTitle').value.trim();
    const author = document.getElementById('bookAuthor').value.trim();
    const category = document.getElementById('bookCategory').value.trim();
    const copies = parseInt(document.getElementById('bookCopies').value, 10);
    const rack = document.getElementById('bookRack').value.trim();

    if (books.some(b => b.bookId === id)) {
      alert(`[Duplicate ID Error] Book ID ${id} already exists in the catalog!`);
      return;
    }

    books.push({
      bookId: id,
      title: title,
      author: author,
      category: category,
      totalCopies: copies,
      availableCopies: copies,
      shelfLocation: rack
    });

    save();
    logActivity(`REGISTER: Added "${title}" (ID: #${id}) to rack ${rack}.`);
    addBookForm.reset();
    addModal.classList.remove('active');
  });

  // Table actions delegation
  catalogBody.addEventListener('click', (e) => {
    const issueBtn = e.target.closest('.issue-btn');
    const returnBtn = e.target.closest('.return-btn');

    if (issueBtn) {
      const id = parseInt(issueBtn.dataset.id, 10);
      const book = books.find(b => b.bookId === id);
      if (book && book.availableCopies > 0) {
        issueBookIdInput.value = id;
        issueBookTitleText.textContent = `Issuing: "${book.title}" (ID: #${id})`;
        issueModal.classList.add('active');
      }
    }

    if (returnBtn) {
      const id = parseInt(returnBtn.dataset.id, 10);
      const book = books.find(b => b.bookId === id);
      if (book && book.availableCopies < book.totalCopies) {
        book.availableCopies++;
        save();
        logActivity(`RETURN: Book ID #${id} ("${book.title}") returned to stock.`);
      }
    }
  });

  // Issue Form Submit
  issueForm.addEventListener('submit', (e) => {
    e.preventDefault();
    const id = parseInt(issueBookIdInput.value, 10);
    const borrower = document.getElementById('borrowerId').value.trim();
    const book = books.find(b => b.bookId === id);

    if (book && book.availableCopies > 0) {
      book.availableCopies--;
      save();
      logActivity(`CHECKOUT: Book ID #${id} ("${book.title}") issued to ${borrower}.`);
      issueForm.reset();
      issueModal.classList.remove('active');
    }
  });

  resetDataBtn.addEventListener('click', () => {
    if (confirm('Reset catalog to default engineering textbooks?')) {
      books = JSON.parse(JSON.stringify(defaultBooks));
      save();
      logActivity('SYSTEM: Database reset to factory default catalog.');
    }
  });

  // Initial render
  render();
});
