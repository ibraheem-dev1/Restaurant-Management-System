const express = require('express');
const { spawn } = require('child_process');
const path = require('path');
const fs = require('fs');
const cors = require('cors');

const app = express();
const PORT = 3000;

// Middleware
app.use(express.json());
app.use(cors());
app.use(express.static('public')); // Serve static files from public directory

// Pizza menu data (matching HTML frontend)
const pizzaMenu = {
    1: { name: "Chicken Tikka", price: 2000 },
    2: { name: "Arabic Ranch", price: 2500 },
    3: { name: "Chicken Fajita", price: 2400 },
    4: { name: "Cheese Lover", price: 2200 },
    5: { name: "Chicken Supreme", price: 2700 },
    6: { name: "All Veggie", price: 2000 },
    7: { name: "Garlic West", price: 2100 },
    8: { name: "Beef Bold", price: 3000 },
    9: { name: "Phantom", price: 3000 },
    10: { name: "Mexican Delight", price: 2800 }
};

// Delivery locations (matching HTML frontend)
const deliveryLocations = {
    1: "Chauburji",
    2: "Shadman", 
    3: "Islampura",
    4: "Johar Town",
    5: "Anarkali"
};

// In-memory storage for orders
let orders = {
    takeAway: [],
    dineIn: [],
    homeDelivery: [],
    served: []
};

// Routes

// Get menu
app.get('/api/menu', (req, res) => {
    res.json({
        success: true,
        menu: pizzaMenu
    });
});

// Get delivery locations
app.get('/api/delivery-locations', (req, res) => {
    res.json({
        success: true,
        locations: deliveryLocations
    });
});

// Place Take-Away Order
app.post('/api/orders/takeaway', (req, res) => {
    try {
        const { name, age, pizzaIndex, quantity } = req.body;
        
        if (!pizzaMenu[pizzaIndex]) {
            return res.status(400).json({
                success: false,
                message: "Invalid pizza selection"
            });
        }

        const pizza = pizzaMenu[pizzaIndex];
        const bill = quantity * pizza.price;
        
        const order = {
            id: Date.now(),
            name,
            age: parseInt(age),
            dishname: pizza.name,
            quantity: parseInt(quantity),
            bill,
            type: 'takeaway',
            timestamp: new Date()
        };

        // Insert based on age priority (older customers first)
        let inserted = false;
        for (let i = 0; i < orders.takeAway.length; i++) {
            if (orders.takeAway[i].age < order.age) {
                orders.takeAway.splice(i, 0, order);
                inserted = true;
                break;
            }
        }
        if (!inserted) {
            orders.takeAway.push(order);
        }

        res.json({
            success: true,
            message: `Take-Away order placed successfully for ${name}!\nPizza: ${pizza.name}\nQuantity: ${quantity}\nTotal Bill: Rs. ${bill}`,
            order
        });
    } catch (error) {
        console.error('Error placing takeaway order:', error);
        res.status(500).json({
            success: false,
            message: "Error placing take-away order"
        });
    }
});

// Place Dine-In Order
app.post('/api/orders/dinein', (req, res) => {
    try {
        const { name, age, pizzaIndex, quantity } = req.body;
        
        if (!pizzaMenu[pizzaIndex]) {
            return res.status(400).json({
                success: false,
                message: "Invalid pizza selection"
            });
        }

        const pizza = pizzaMenu[pizzaIndex];
        const bill = quantity * pizza.price;
        
        const order = {
            id: Date.now(),
            name,
            age: parseInt(age),
            dishname: pizza.name,
            quantity: parseInt(quantity),
            bill,
            type: 'dinein',
            timestamp: new Date()
        };

        // FIFO - First Come First Served
        orders.dineIn.push(order);

        res.json({
            success: true,
            message: `Dine-In order placed successfully for ${name}!\nPizza: ${pizza.name}\nQuantity: ${quantity}\nTotal Bill: Rs. ${bill}`,
            order
        });
    } catch (error) {
        console.error('Error placing dinein order:', error);
        res.status(500).json({
            success: false,
            message: "Error placing dine-in order"
        });
    }
});

// Place Home Delivery Order
app.post('/api/orders/delivery', (req, res) => {
    try {
        const { name, age, pizzaIndex, quantity, deliveryLocation } = req.body;
        
        if (!pizzaMenu[pizzaIndex] || !deliveryLocations[deliveryLocation]) {
            return res.status(400).json({
                success: false,
                message: "Invalid pizza or delivery location selection"
            });
        }

        const pizza = pizzaMenu[pizzaIndex];
        const location = deliveryLocations[deliveryLocation];
        
        // Delivery charges calculation
        const deliveryDistances = { 1: 2, 2: 3, 3: 5, 4: 7, 5: 4 }; // km
        const deliveryChargesPerKM = 50;
        const distance = deliveryDistances[deliveryLocation];
        const deliveryCharges = distance * deliveryChargesPerKM;
        const bill = (quantity * pizza.price) + deliveryCharges;
        
        const order = {
            id: Date.now(),
            name,
            age: parseInt(age),
            dishname: pizza.name,
            quantity: parseInt(quantity),
            bill,
            type: 'delivery',
            address: location,
            distance,
            deliveryCharges,
            timestamp: new Date()
        };

        // LIFO - Last In First Out (Stack)
        orders.homeDelivery.push(order);

        res.json({
            success: true,
            message: `Home Delivery order placed successfully for ${name}!\nPizza: ${pizza.name}\nQuantity: ${quantity}\nDelivery Location: ${location}\nDelivery Charges: Rs. ${deliveryCharges}\nTotal Bill: Rs. ${bill}`,
            order
        });
    } catch (error) {
        console.error('Error placing delivery order:', error);
        res.status(500).json({
            success: false,
            message: "Error placing delivery order"
        });
    }
});

// Serve Take-Away Order
app.post('/api/serve/takeaway', (req, res) => {
    try {
        if (orders.takeAway.length === 0) {
            return res.json({
                success: false,
                message: "No Take-Away customers waiting to be served."
            });
        }

        const servedOrder = orders.takeAway.shift(); // Remove first (highest priority)
        servedOrder.servedAt = new Date();
        orders.served.push(servedOrder);

        res.json({
            success: true,
            message: `Take-Away order served successfully!\nCustomer: ${servedOrder.name}\nOrder: ${servedOrder.dishname} x${servedOrder.quantity}\nBill: Rs. ${servedOrder.bill}`,
            order: servedOrder
        });
    } catch (error) {
        console.error('Error serving takeaway order:', error);
        res.status(500).json({
            success: false,
            message: "Error serving take-away order"
        });
    }
});

// Serve Dine-In Order
app.post('/api/serve/dinein', (req, res) => {
    try {
        if (orders.dineIn.length === 0) {
            return res.json({
                success: false,
                message: "No Dine-In customers waiting to be served."
            });
        }

        const servedOrder = orders.dineIn.shift(); // Remove first (FIFO)
        servedOrder.servedAt = new Date();
        orders.served.push(servedOrder);

        res.json({
            success: true,
            message: `Dine-In order served successfully!\nCustomer: ${servedOrder.name}\nOrder: ${servedOrder.dishname} x${servedOrder.quantity}\nBill: Rs. ${servedOrder.bill}`,
            order: servedOrder
        });
    } catch (error) {
        console.error('Error serving dinein order:', error);
        res.status(500).json({
            success: false,
            message: "Error serving dine-in order"
        });
    }
});

// Serve Home Delivery Order
app.post('/api/serve/delivery', (req, res) => {
    try {
        if (orders.homeDelivery.length === 0) {
            return res.json({
                success: false,
                message: "No Home Delivery orders waiting to be served."
            });
        }

        const servedOrder = orders.homeDelivery.pop(); // Remove last (LIFO)
        servedOrder.servedAt = new Date();
        orders.served.push(servedOrder);

        res.json({
            success: true,
            message: `Home Delivery order served successfully!\nCustomer: ${servedOrder.name}\nOrder: ${servedOrder.dishname} x${servedOrder.quantity}\nDelivery Address: ${servedOrder.address}\nBill: Rs. ${servedOrder.bill}`,
            order: servedOrder
        });
    } catch (error) {
        console.error('Error serving delivery order:', error);
        res.status(500).json({
            success: false,
            message: "Error serving delivery order"
        });
    }
});

// Serve All Orders
app.post('/api/serve/all', (req, res) => {
    try {
        let servedCount = 0;
        let servedDetails = [];
        
        // Serve all take-away orders
        while (orders.takeAway.length > 0) {
            const order = orders.takeAway.shift();
            order.servedAt = new Date();
            orders.served.push(order);
            servedDetails.push(`${order.name} (Take-Away)`);
            servedCount++;
        }
        
        // Serve all dine-in orders
        while (orders.dineIn.length > 0) {
            const order = orders.dineIn.shift();
            order.servedAt = new Date();
            orders.served.push(order);
            servedDetails.push(`${order.name} (Dine-In)`);
            servedCount++;
        }
        
        // Serve all delivery orders
        while (orders.homeDelivery.length > 0) {
            const order = orders.homeDelivery.pop();
            order.servedAt = new Date();
            orders.served.push(order);
            servedDetails.push(`${order.name} (Delivery)`);
            servedCount++;
        }

        if (servedCount === 0) {
            res.json({
                success: false,
                message: "No pending orders to serve."
            });
        } else {
            res.json({
                success: true,
                message: `All pending orders served successfully!\nTotal customers served: ${servedCount}\n\nServed customers:\n${servedDetails.join('\n')}`,
                servedCount
            });
        }
    } catch (error) {
        console.error('Error serving all orders:', error);
        res.status(500).json({
            success: false,
            message: "Error serving all orders"
        });
    }
});

// Get orders by type
app.get('/api/orders/:type', (req, res) => {
    const { type } = req.params;
    
    try {
        let orderList;
        let displayName;
        
        switch(type) {
            case 'takeaway':
                orderList = orders.takeAway;
                displayName = 'Take-Away';
                break;
            case 'dinein':
                orderList = orders.dineIn;
                displayName = 'Dine-In';
                break;
            case 'delivery':
                orderList = orders.homeDelivery;
                displayName = 'Home Delivery';
                break;
            case 'served':
                orderList = orders.served;
                displayName = 'Served';
                break;
            default:
                return res.status(400).json({
                    success: false,
                    message: "Invalid order type"
                });
        }

        if (orderList.length === 0) {
            res.json({
                success: true,
                message: `No ${displayName} orders found.`,
                orders: []
            });
        } else {
            res.json({
                success: true,
                orders: orderList
            });
        }
    } catch (error) {
        console.error('Error getting orders:', error);
        res.status(500).json({
            success: false,
            message: "Error retrieving orders"
        });
    }
});

// Search served orders
app.get('/api/search/:name', (req, res) => {
    try {
        const { name } = req.params;
        const customer = orders.served.find(order => 
            order.name.toLowerCase().includes(name.toLowerCase())
        );

        if (customer) {
            res.json({
                success: true,
                customer
            });
        } else {
            res.json({
                success: false,
                message: `No served customer found with name: "${name}"`
            });
        }
    } catch (error) {
        console.error('Error searching customer:', error);
        res.status(500).json({
            success: false,
            message: "Error searching for customer"
        });
    }
});

// Get pending orders bill
app.get('/api/bills/pending', (req, res) => {
    try {
        const takeAwayTotal = orders.takeAway.reduce((sum, order) => sum + order.bill, 0);
        const dineInTotal = orders.dineIn.reduce((sum, order) => sum + order.bill, 0);
        const deliveryTotal = orders.homeDelivery.reduce((sum, order) => sum + order.bill, 0);
        const total = takeAwayTotal + dineInTotal + deliveryTotal;

        res.json({
            success: true,
            bills: {
                takeAway: takeAwayTotal,
                dineIn: dineInTotal,
                delivery: deliveryTotal,
                total
            }
        });
    } catch (error) {
        console.error('Error getting pending bills:', error);
        res.status(500).json({
            success: false,
            message: "Error calculating pending bills"
        });
    }
});

// Get total earnings
app.get('/api/bills/earnings', (req, res) => {
    try {
        const totalEarnings = orders.served.reduce((sum, order) => sum + order.bill, 0);

        res.json({
            success: true,
            totalEarnings
        });
    } catch (error) {
        console.error('Error getting total earnings:', error);
        res.status(500).json({
            success: false,
            message: "Error calculating total earnings"
        });
    }
});

// Clear served orders
app.delete('/api/orders/served', (req, res) => {
    try {
        const clearedCount = orders.served.length;
        orders.served = [];
        
        res.json({
            success: true,
            message: `Served orders history cleared successfully!\nTotal records cleared: ${clearedCount}`
        });
    } catch (error) {
        console.error('Error clearing served orders:', error);
        res.status(500).json({
            success: false,
            message: "Error clearing served orders"
        });
    }
});

// Get all orders (for debugging)
app.get('/api/orders', (req, res) => {
    res.json({
        success: true,
        orders: {
            takeAway: orders.takeAway,
            dineIn: orders.dineIn,
            homeDelivery: orders.homeDelivery,
            served: orders.served
        }
    });
});

// Serve the HTML file
app.get('/', (req, res) => {
    res.sendFile(path.join(__dirname, 'index.html'));
});

// Start server
app.listen(PORT, () => {
    console.log(`🍕 Pizza Management System Server running on http://localhost:${PORT}`);
    console.log('📁 Make sure your index.html file is in the same directory as server.js');
    console.log('🚀 Server ready to handle API requests!');
});

// Graceful shutdown
process.on('SIGINT', () => {
    console.log('\n🛑 Shutting down server...');
    process.exit(0);
});