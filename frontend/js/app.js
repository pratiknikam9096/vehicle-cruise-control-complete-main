const API = "http://localhost:8000";

async function api(path) {
  try {
    let res = await fetch(API + path);
    if (res.headers.get("content-type")?.includes("application/json"))
      return await res.json();
    return await res.text();
  } catch {
    return null;
  }
}

/* Controls */
function setSpeed() {
  let v = document.getElementById("speedInput").value;
  api(`/set_speed?value=${v}`);
}

function increase() { api("/increase"); }
function decrease() { api("/decrease"); }
function brake() { api("/brake"); }
function toggleACC() { api("/toggle_acc"); }

/* Animate Target Speed */
function animateTarget(newValue) {
  let el = document.getElementById("targetValue");
  el.innerText = newValue;

  el.classList.add("changed");
  setTimeout(() => el.classList.remove("changed"), 250);
}

/* MAIN DASHBOARD LOOP */
async function updateDashboard() {
  let data = await api("/status");
  if (!data) return;

  // === SPEED ===
  document.getElementById("speedValue").innerText =
    data.current_speed.toFixed(0);

  let speedAngle = (data.current_speed / 240) * 240 - 120;
  document.getElementById("speedNeedle").style.transform =
    `rotate(${speedAngle}deg)`;

  // === TARGET SPEED (ANIMATED) ===
  animateTarget(Math.round(data.target_speed));

  // === RPM (from backend physics) ===
  document.getElementById("rpmValue").innerText = Math.round(data.rpm);
  document.getElementById("rpmInfo").innerText = Math.round(data.rpm);

  let rpmAngle = (data.rpm / 8000) * 240 - 120;
  document.getElementById("rpmNeedle").style.transform =
    `rotate(${rpmAngle}deg)`;

  // === THROTTLE (%) ===
  document.getElementById("throttleValue").innerText =
    Math.round(data.throttle * 100);

  // === GEAR ===
  document.getElementById("gearValue").innerText = data.gear;

  // === FUEL ===
  document.getElementById("fuelLevel").style.width =
    Math.max(5, 70 - data.current_speed * 0.12) + "%";

  // === ACC STATUS ===
  document.getElementById("cruiseStatus").innerText =
    data.acc_on ? "ACC ACTIVE" :
    data.cruise_on ? "CRUISE ACTIVE" : "CRUISE OFF";

  // === TIME ===
  document.getElementById("time").innerText =
    new Date().toLocaleTimeString([], {hour: "2-digit", minute:"2-digit"});
}

setInterval(updateDashboard, 100);
