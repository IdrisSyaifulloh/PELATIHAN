const express = require("express");
const cors = require("cors");
const { PrismaClient } = require("@prisma/client");

const app = express();
const prisma = new PrismaClient();

const port = process.env.PORT || 4000;

const allowedOrigins = (
  process.env.CORS_ORIGIN ||
  "http://localhost:3000,http://localhost:3001"
)
  .split(",")
  .map((origin) => origin.trim())
  .filter(Boolean);

// Middleware
app.use(cors({ origin: allowedOrigins }));
app.use(express.json());

// Logger semua request
app.use((req, res, next) => {
  const now = new Date().toISOString();

  console.log("================================");
  console.log(`[${now}] ${req.method} ${req.originalUrl}`);
  console.log("IP:", req.ip);
  console.log("Headers:", {
    "content-type": req.headers["content-type"],
    "user-agent": req.headers["user-agent"],
  });

  next();
});

// Cek server hidup
app.get("/", (req, res) => {
  console.log("Root endpoint accessed");

  res.send("Backend sensor is running");
});

// POST data sensor dari ESP32
app.post("/api/sensor", async (req, res) => {
  try {
    console.log("Body diterima dari ESP32:");
    console.log(req.body);

    const { temperature, humidity } = req.body;

    if (temperature === undefined || humidity === undefined) {
      console.log("Data tidak lengkap");

      return res.status(400).json({
        error: "temperature dan humidity wajib dikirim",
      });
    }

    const data = await prisma.sensor.create({
      data: {
        temperature: Number(temperature),
        humidity: Number(humidity),
      },
    });

    console.log("Data berhasil disimpan ke database:");
    console.log(data);

    res.json(data);
  } catch (error) {
    console.error("Error POST /api/sensor:");
    console.error(error);

    res.status(500).json({
      error: "Gagal menyimpan data sensor",
    });
  }
});

// GET latest
app.get("/api/sensor", async (req, res) => {
  try {
    console.log("Mengambil data sensor terbaru");

    const data = await prisma.sensor.findFirst({
      orderBy: {
        createdAt: "desc",
      },
    });

    console.log("Data terbaru:");
    console.log(data);

    res.json(data);
  } catch (error) {
    console.error("Error GET /api/sensor:");
    console.error(error);

    res.status(500).json({
      error: "Gagal mengambil data sensor terbaru",
    });
  }
});

// GET history
app.get("/api/sensor/history", async (req, res) => {
  try {
    console.log("Mengambil semua history sensor");

    const data = await prisma.sensor.findMany({
      orderBy: {
        createdAt: "desc",
      },
    });

    console.log(`Jumlah data history: ${data.length}`);

    res.json(data);
  } catch (error) {
    console.error("Error GET /api/sensor/history:");
    console.error(error);

    res.status(500).json({
      error: "Gagal mengambil history sensor",
    });
  }
});

// Start server
app.listen(port, "0.0.0.0", () => {
  console.log("================================");
  console.log(`Server running on http://0.0.0.0:${port}`);
  console.log(`Local test: http://localhost:${port}`);
  console.log("================================");
});