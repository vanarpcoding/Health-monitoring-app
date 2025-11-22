import 'package:flutter/material.dart';
import 'package:healthcare/page1.dart';
import 'package:http/http.dart' as http;
import 'dart:convert';

// Updated HealthData model to match ESP32 response
class HealthData {
  final double temperatureC;
  final double temperatureF;

  HealthData({
    required this.temperatureC,
    required this.temperatureF,
  });

  factory HealthData.fromJson(Map<String, dynamic> json) {
    return HealthData(
      temperatureC: (json['temperature_C'] ?? 0.0).toDouble(),
      temperatureF: (json['temperature_F'] ?? 0.0).toDouble(),
    );
  }
}

class HomePage extends StatefulWidget {
  const HomePage({super.key});

  @override
  State<HomePage> createState() => _HomePageState();
}

class _HomePageState extends State<HomePage> {
  HealthData? healthData;
  bool isLoading = false;

  // Replace with your ESP32's IP address
  final String esp32Url = 'http://192.168.1.6/temperature'; // Update this URL

  @override
  void initState() {
    super.initState();
    fetchHealthData();
  }

  Future<void> fetchHealthData() async {
    setState(() {
      isLoading = true;
    });
    try {
      final response = await http.get(Uri.parse(esp32Url));
      if (response.statusCode == 200) {
        final data = jsonDecode(response.body);
        setState(() {
          healthData = HealthData.fromJson(data);
          isLoading = false;
        });
      }
    } catch (e) {
      print('Error fetching data: $e');
      setState(() {
        isLoading = false;
      });
    }
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: const Text(
          'Health Monitoring',
          style: TextStyle(color: Colors.white),
        ),
        centerTitle: true,
        backgroundColor: Colors.blue[900],
      ),
      backgroundColor: Colors.white,
      body: Padding(
        padding: const EdgeInsets.all(16.0),
        child: Column(
          children: [
            Row(
              mainAxisAlignment: MainAxisAlignment.spaceBetween,
              children: [
                Image.asset(
                  'assets/images/watch.jpeg.jpg',
                  width: 160,
                  height: 160,
                ),
                Column(
                  crossAxisAlignment: CrossAxisAlignment.end,
                  children: [
                    Row(
                      children: [
                        Icon(Icons.battery_full, color: Colors.green),
                        const SizedBox(width: 5),
                        const Text(
                          "Battery: 85%",
                          style: TextStyle(
                              fontSize: 16, fontWeight: FontWeight.bold),
                        ),
                      ],
                    ),
                    const SizedBox(height: 5),
                    Row(
                      children: [
                        Icon(Icons.access_time, color: Colors.blue),
                        const SizedBox(width: 5),
                        const Text(
                          "Time Left: 4h 30m",
                          style: TextStyle(
                              fontSize: 16, fontWeight: FontWeight.bold),
                        ),
                      ],
                    ),
                  ],
                ),
              ],
            ),
            const SizedBox(height: 100),
            Expanded(
              child: isLoading
                  ? const Center(child: CircularProgressIndicator())
                  : GridView.count(
                      crossAxisCount: 2,
                      crossAxisSpacing: 16,
                      mainAxisSpacing: 16,
                      children: [
                        _buildTile(
                          title: "Heart Rate",
                          icon: Icons.favorite,
                          color: Colors.redAccent,
                          value:
                              '--', // Placeholder since ESP32 doesn't send this
                        ),
                        _buildTile(
                          title: "Pulse",
                          icon: Icons.monitor_heart,
                          color: Colors.purpleAccent,
                          value:
                              '--', // Placeholder since ESP32 doesn't send this
                        ),
                        _buildTile(
                          title: "Oxygen Level",
                          icon: Icons.air,
                          color: Colors.blueAccent,
                          value:
                              '--', // Placeholder since ESP32 doesn't send this
                        ),
                        _buildTile(
                          title: "Temperature",
                          icon: Icons.thermostat,
                          color: Colors.orangeAccent,
                          value: healthData?.temperatureC.toStringAsFixed(1) ??
                              '--',
                        ),
                      ],
                    ),
            ),
          ],
        ),
      ),
    );
  }

  Widget _buildTile({
    required String title,
    required IconData icon,
    required Color color,
    required String value,
  }) {
    return Container(
      decoration: BoxDecoration(
        color: color.withOpacity(0.1),
        borderRadius: BorderRadius.circular(12),
        border: Border.all(color: color, width: 2),
      ),
      child: Column(
        mainAxisAlignment: MainAxisAlignment.center,
        children: [
          Icon(icon, size: 50, color: color),
          const SizedBox(height: 10),
          Text(
            title,
            style: const TextStyle(
                fontSize: 16, fontWeight: FontWeight.bold, color: Colors.black),
          ),
          const SizedBox(height: 5),
          Text(
            value,
            style: const TextStyle(
                fontSize: 14,
                fontWeight: FontWeight.normal,
                color: Colors.black),
          ),
        ],
      ),
    );
  }
}

void main() {
  runApp(const MaterialApp(
    home: SplashScreen(),
  ));
}
