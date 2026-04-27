# Pizza Management System

A pizza order management project with two implementations in the same repository:

- Web version: Node.js + Express backend with an HTML frontend.
- Console version: C++ application implementing order management data structures.

## Features

- Manage 3 order types:
  - Take-Away
  - Dine-In
  - Home Delivery
- Different serving logic by type:
  - Take-Away uses age priority
  - Dine-In uses FIFO
  - Home Delivery uses LIFO
- Serve individual orders or serve all pending orders
- View pending and served orders
- Search served customers
- View pending bill totals and served earnings

## Project Structure

```text
pizza-management-system/
|-- a.cpp                # C++ console version
|-- project.cpp          # C++ API/alternate version
|-- server.js            # Node.js backend
|-- package.json         # Node dependencies
|-- public/
|   `-- index.html       # Web frontend
`-- README.md
```

## Prerequisites

For web version:

- Node.js 18+ (recommended)
- npm

For C++ version:

- g++ (or GCC toolchain with C++ support)

## Run the Web Version

1. Install dependencies:

```bash
npm install
```

2. Start the server:

```bash
node server.js
```

3. Open in browser:

```text
http://localhost:3000
```

## Run the C++ Console Version

Compile and run `a.cpp`:

```bash
g++ a.cpp -o pizza_app
./pizza_app
```

On Windows PowerShell (if needed):

```powershell
g++ a.cpp -o pizza_app.exe
.\pizza_app.exe
```

You can similarly compile `project.cpp`:

```bash
g++ project.cpp -o pizza_project
./pizza_project
```

## API Overview (Web Version)

Main backend endpoints in `server.js`:

- `GET /api/menu`
- `GET /api/delivery-locations`
- `POST /api/orders/takeaway`
- `POST /api/orders/dinein`
- `POST /api/orders/delivery`
- `POST /api/serve/takeaway`
- `POST /api/serve/dinein`
- `POST /api/serve/delivery`
- `POST /api/serve/all`
- `GET /api/orders/:type`
- `GET /api/search/:name`
- `GET /api/bills/pending`
- `GET /api/bills/earnings`
- `DELETE /api/orders/served`

## Notes

- Orders are stored in memory in the web version, so restarting the server clears data.
- This repository contains both learning/prototype and web app code in parallel.

## Author

Created for a Pizza Management System project.