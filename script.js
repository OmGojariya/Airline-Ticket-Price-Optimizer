let flightData = [];
let cities = [];

document.addEventListener('DOMContentLoaded', function() {
    loadFlightData();
    setupEventListeners();
    updateCityInputs();
    initializeComplexityChart();
});

function setupEventListeners() {
    document.querySelectorAll('.tab-btn').forEach(btn => {
        btn.addEventListener('click', function() {
            const tabName = this.getAttribute('data-tab');
            switchTab(tabName);
        });
    });

    document.querySelectorAll('.nav-link').forEach(link => {
        link.addEventListener('click', function(e) {
            e.preventDefault();
            document.querySelectorAll('.nav-link').forEach(l => l.classList.remove('active'));
            this.classList.add('active');
        });
    });
}

function switchTab(tabName) {
    document.querySelectorAll('.tab-btn').forEach(btn => {
        btn.classList.remove('active');
    });
    document.querySelector(`[data-tab="${tabName}"]`).classList.add('active');

    document.querySelectorAll('.tab-content').forEach(content => {
        content.classList.remove('active');
    });
    document.getElementById(tabName).classList.add('active');
}

function loadFlightData() {
    const cityNames = ["Ahmedabad", "Mumbai", "Delhi", "Bengaluru", "Chennai", "Kolkata"];
    const airlines = ["Indigo", "AirAsia", "AirIndia", "SpiceJet", "Vistara", "GoAir"];
    
    cities = cityNames;
    flightData = [];
    
    let id = 100;
    
    for (let d = 1; d <= 14; d++) {
        const date = `2025-11-${String(d).padStart(2, '0')}`;
        
        for (let src of cityNames) {
            for (let dst of cityNames) {
                if (src !== dst) {
                    for (let airline of airlines) {
                        const basePrice = 2500 + Math.floor(Math.random() * 1500);
                        const dateVariance = (d % 7 === 0 || d % 7 === 6) ? 500 : 0;
                        const noise = Math.floor(Math.random() * 300) - 150;
                        const price = Math.max(1200, basePrice + dateVariance + noise);
                        const duration = 60 + Math.floor(Math.random() * 180);
                        
                        flightData.push({
                            id: `F${id++}`,
                            src: src,
                            dst: dst,
                            date: date,
                            price: price,
                            duration: duration,
                            airline: airline
                        });
                    }
                }
            }
        }
    }
    
    populateCityDropdowns();
}

function populateCityDropdowns() {
    const dropdowns = ['trend-source', 'trend-destination', 'greedy-source', 'greedy-destination'];
    
    dropdowns.forEach(id => {
        const select = document.getElementById(id);
        select.innerHTML = '<option value="">Select City</option>';
        cities.forEach(city => {
            const option = document.createElement('option');
            option.value = city;
            option.textContent = city;
            select.appendChild(option);
        });
    });
}

function analyzeTrend() {
    const src = document.getElementById('trend-source').value;
    const dst = document.getElementById('trend-destination').value;
    
    if (!src || !dst) {
        alert('Please select both source and destination cities');
        return;
    }
    
    if (src === dst) {
        alert('Source and destination cannot be the same');
        return;
    }
    
    const routeFlights = flightData.filter(f => f.src === src && f.dst === dst)
                                    .sort((a, b) => a.date.localeCompare(b.date));
    
    if (routeFlights.length === 0) {
        alert('No flights found for this route');
        return;
    }
    
    const prices = routeFlights.map(f => f.price);
    const result = findMinDivideConquer(prices, 0, prices.length - 1);
    const bestFlight = routeFlights[result.minIndex];
    
    document.getElementById('trend-price').textContent = `₹${bestFlight.price}`;
    document.getElementById('trend-date').textContent = bestFlight.date;
    document.getElementById('trend-airline').textContent = bestFlight.airline;
    document.getElementById('trend-duration').textContent = `${bestFlight.duration} min`;
    
    document.getElementById('trend-results').classList.remove('hidden');
    
    drawTrendChart(routeFlights, result.minIndex);
    
    document.getElementById('trend-results').scrollIntoView({ behavior: 'smooth', block: 'nearest' });
}

function findMinDivideConquer(arr, l, r) {
    if (l === r) {
        return { minPrice: arr[l], minIndex: l };
    }
    
    const m = Math.floor((l + r) / 2);
    const left = findMinDivideConquer(arr, l, m);
    const right = findMinDivideConquer(arr, m + 1, r);
    
    if (left.minPrice <= right.minPrice) {
        return left;
    } else {
        return right;
    }
}

function drawTrendChart(flights, minIndex) {
    const ctx = document.getElementById('trendChart');
    
    if (window.trendChartInstance) {
        window.trendChartInstance.destroy();
    }
    
    const labels = flights.map(f => f.date.substring(5));
    const prices = flights.map(f => f.price);
    
    const pointBackgroundColors = prices.map((_, i) => i === minIndex ? '#10B981' : '#4F46E5');
    const pointRadius = prices.map((_, i) => i === minIndex ? 8 : 4);
    
    window.trendChartInstance = new Chart(ctx, {
        type: 'line',
        data: {
            labels: labels,
            datasets: [{
                label: 'Price (₹)',
                data: prices,
                borderColor: '#4F46E5',
                backgroundColor: 'rgba(79, 70, 229, 0.1)',
                tension: 0.4,
                fill: true,
                pointBackgroundColor: pointBackgroundColors,
                pointBorderColor: pointBackgroundColors,
                pointRadius: pointRadius,
                pointHoverRadius: 10
            }]
        },
        options: {
            responsive: true,
            plugins: {
                legend: {
                    display: true,
                    position: 'top'
                },
                tooltip: {
                    callbacks: {
                        label: function(context) {
                            return `Price: ₹${context.parsed.y}`;
                        }
                    }
                }
            },
            scales: {
                y: {
                    beginAtZero: false,
                    ticks: {
                        callback: function(value) {
                            return '₹' + value;
                        }
                    }
                }
            }
        }
    });
}

function findCheapestFlight() {
    const src = document.getElementById('greedy-source').value;
    const dst = document.getElementById('greedy-destination').value;
    const date = document.getElementById('greedy-date').value;
    
    if (!src || !dst || !date) {
        alert('Please fill in all fields');
        return;
    }
    
    if (src === dst) {
        alert('Source and destination cannot be the same');
        return;
    }
    
    const availableFlights = flightData.filter(f => 
        f.src === src && f.dst === dst && f.date === date
    );
    
    if (availableFlights.length === 0) {
        alert('No flights found for this route and date');
        return;
    }
    
    const cheapest = availableFlights.reduce((min, flight) => 
        flight.price < min.price ? flight : min
    );
    
    document.getElementById('greedy-flight-id').textContent = cheapest.id;
    document.getElementById('greedy-flight-airline').textContent = cheapest.airline;
    document.getElementById('greedy-src').textContent = cheapest.src;
    document.getElementById('greedy-dst').textContent = cheapest.dst;
    document.getElementById('greedy-flight-date').textContent = cheapest.date;
    document.getElementById('greedy-flight-duration').textContent = `${cheapest.duration} min`;
    document.getElementById('greedy-flight-price').textContent = `₹${cheapest.price}`;
    
    document.getElementById('greedy-results').classList.remove('hidden');
    
    document.getElementById('greedy-results').scrollIntoView({ behavior: 'smooth', block: 'nearest' });
}

function updateCityInputs() {
    const count = parseInt(document.getElementById('city-count').value);
    const container = document.getElementById('city-inputs');
    container.innerHTML = '';
    
    for (let i = 0; i < count; i++) {
        const formGroup = document.createElement('div');
        formGroup.className = 'form-group';
        
        const label = document.createElement('label');
        label.textContent = `City ${i + 1}`;
        
        const select = document.createElement('select');
        select.className = 'form-control';
        select.id = `city-${i}`;
        
        select.innerHTML = '<option value="">Select City</option>';
        cities.forEach(city => {
            const option = document.createElement('option');
            option.value = city;
            option.textContent = city;
            select.appendChild(option);
        });
        
        formGroup.appendChild(label);
        formGroup.appendChild(select);
        container.appendChild(formGroup);
    }
}

function optimizeMultiCity() {
    const count = parseInt(document.getElementById('city-count').value);
    const selectedCities = [];
    
    for (let i = 0; i < count; i++) {
        const city = document.getElementById(`city-${i}`).value;
        if (!city) {
            alert(`Please select City ${i + 1}`);
            return;
        }
        if (selectedCities.includes(city)) {
            alert('Please select different cities');
            return;
        }
        selectedCities.push(city);
    }
    
    const n = selectedCities.length;
    const cost = Array(n).fill(0).map(() => Array(n).fill(Infinity));
    
    for (let i = 0; i < n; i++) {
        for (let j = 0; j < n; j++) {
            if (i !== j) {
                const flights = flightData.filter(f => 
                    f.src === selectedCities[i] && f.dst === selectedCities[j]
                );
                if (flights.length > 0) {
                    cost[i][j] = Math.min(...flights.map(f => f.price));
                }
            }
        }
    }
    
    const result = tspBitmaskDP(cost, n);
    
    if (result.cost === Infinity) {
        alert('No feasible route found');
        return;
    }
    
    document.getElementById('multicity-cost').textContent = `₹${result.cost}`;
    document.getElementById('multicity-count').textContent = n;
    
    const pathContainer = document.getElementById('multicity-path');
    pathContainer.innerHTML = '';
    
    result.path.forEach((cityIndex, step) => {
        const routeStep = document.createElement('div');
        routeStep.className = 'route-step';
        
        const stepNumber = document.createElement('div');
        stepNumber.className = 'step-number';
        stepNumber.textContent = step + 1;
        
        const stepCity = document.createElement('div');
        stepCity.className = 'step-city';
        stepCity.textContent = selectedCities[cityIndex];
        
        routeStep.appendChild(stepNumber);
        routeStep.appendChild(stepCity);
        
        if (step < result.path.length - 1) {
            const arrow = document.createElement('div');
            arrow.className = 'step-arrow';
            arrow.textContent = '→';
            routeStep.appendChild(arrow);
        }
        
        pathContainer.appendChild(routeStep);
    });
    
    document.getElementById('multicity-time-complexity').textContent = `O(2^${n} × ${n}²)`;
    document.getElementById('multicity-space-complexity').textContent = `O(2^${n} × ${n})`;
    document.getElementById('multicity-states').textContent = Math.pow(2, n) * n;
    
    document.getElementById('multicity-results').classList.remove('hidden');
    
    document.getElementById('multicity-results').scrollIntoView({ behavior: 'smooth', block: 'nearest' });
}

function tspBitmaskDP(cost, n) {
    const FULL = (1 << n);
    const INF = Infinity;
    
    const dp = Array(FULL).fill(0).map(() => Array(n).fill(INF));
    const parent = Array(FULL).fill(0).map(() => Array(n).fill(-1));
    
    dp[1 << 0][0] = 0;
    
    for (let mask = 0; mask < FULL; mask++) {
        for (let u = 0; u < n; u++) {
            if (dp[mask][u] < INF) {
                for (let v = 0; v < n; v++) {
                    if (!(mask & (1 << v)) && cost[u][v] < INF) {
                        const nmask = mask | (1 << v);
                        const cand = dp[mask][u] + cost[u][v];
                        if (cand < dp[nmask][v]) {
                            dp[nmask][v] = cand;
                            parent[nmask][v] = u;
                        }
                    }
                }
            }
        }
    }
    
    let bestCost = INF;
    let endp = -1;
    for (let i = 0; i < n; i++) {
        if (dp[FULL - 1][i] < bestCost) {
            bestCost = dp[FULL - 1][i];
            endp = i;
        }
    }
    
    if (bestCost >= INF) {
        return { cost: INF, path: [] };
    }
    
    const path = [];
    let mask = FULL - 1;
    let cur = endp;
    
    while (cur !== -1) {
        path.push(cur);
        const p = parent[mask][cur];
        if (p === -1) break;
        mask ^= (1 << cur);
        cur = p;
    }
    
    path.reverse();
    
    return { cost: bestCost, path: path };
}

function initializeComplexityChart() {
    const ctx = document.getElementById('complexityChart');
    
    const n = [1, 2, 3, 4, 5, 6, 7, 8];
    const nLogN = n.map(x => x * Math.log2(x));
    const exponential = n.map(x => Math.pow(2, x) * x);
    const constant = n.map(() => 1);
    
    new Chart(ctx, {
        type: 'line',
        data: {
            labels: n,
            datasets: [
                {
                    label: 'O(1) - Greedy Space',
                    data: constant,
                    borderColor: '#10B981',
                    backgroundColor: 'rgba(16, 185, 129, 0.1)',
                    tension: 0.4
                },
                {
                    label: 'O(n log n) - Divide & Conquer / Greedy',
                    data: nLogN,
                    borderColor: '#4F46E5',
                    backgroundColor: 'rgba(79, 70, 229, 0.1)',
                    tension: 0.4
                },
                {
                    label: 'O(2^n × n) - Dynamic Programming',
                    data: exponential,
                    borderColor: '#EF4444',
                    backgroundColor: 'rgba(239, 68, 68, 0.1)',
                    tension: 0.4
                }
            ]
        },
        options: {
            responsive: true,
            plugins: {
                legend: {
                    display: true,
                    position: 'top'
                },
                title: {
                    display: true,
                    text: 'Algorithm Complexity Growth Rates'
                }
            },
            scales: {
                y: {
                    beginAtZero: true,
                    title: {
                        display: true,
                        text: 'Operations'
                    }
                },
                x: {
                    title: {
                        display: true,
                        text: 'Input Size (n)'
                    }
                }
            }
        }
    });
}
