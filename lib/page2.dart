import 'package:flutter/material.dart';
import 'package:healthcare/page3login.dart';
//import 'package:healthmonitoringapp/page3login.dart'; // Replace with your login page import

void main() => runApp(DoctorApp());

class DoctorApp extends StatelessWidget {
  const DoctorApp({super.key});

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      debugShowCheckedModeBanner: false,
      theme: ThemeData(
        primarySwatch: Colors.blue,
        scaffoldBackgroundColor: Colors.white,
      ),
      home: intro(),
    );
  }
}

// hi

class intro extends StatelessWidget {
  const intro({super.key});

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      body: PageView(
        children: [
          // First Page
          IntroPage(
            imagePath: 'assets/images/intoimage.jpg',
            title: 'Remote Health Monitoring',
            description:
                'Remote Health Care Monitoring and Alert Generation using AI/ML.',
          ),

          // Second Page
          IntroPage(
            imagePath:
                'assets/images/swipe2.jpeg', // Replace with another image
            title: 'AI-Powered Insights',
            description:
                'Get real-time health analytics powered by AI and Machine Learning.',
          ),

          // Third Page
          IntroPage(
            imagePath:
                'assets/images/swipe3.jpeg', // Replace with another image
            title: 'Seamless Patient Care',
            description:
                'Monitor patients remotely and provide timely assistance.',
          ),
        ],
      ),
    );
  }
}

// Reusable Widget for Each Page
class IntroPage extends StatelessWidget {
  final String imagePath;
  final String title;
  final String description;

  const IntroPage({
    super.key,
    required this.imagePath,
    required this.title,
    required this.description,
  });

  @override
  Widget build(BuildContext context) {
    return Padding(
      padding: const EdgeInsets.all(24.0),
      child: Column(
        mainAxisAlignment: MainAxisAlignment.center,
        crossAxisAlignment: CrossAxisAlignment.center,
        children: [
          // Image Section
          Image.asset(
            imagePath,
            height: 300,
            width: 300,
            fit: BoxFit.cover,
          ),
          const SizedBox(height: 90),

          // Header Section
          Text(
            title,
            style: const TextStyle(
              fontSize: 32,
              fontWeight: FontWeight.bold,
              color: Colors.blue,
            ),
            textAlign: TextAlign.center,
          ),
          const SizedBox(height: 30),

          // Description Text
          Text(
            description,
            style: const TextStyle(
              fontSize: 18,
              color: Colors.black87,
              height: 1.5,
            ),
            textAlign: TextAlign.center,
          ),
          const SizedBox(height: 50),

          // Get Started Button (Only on last page)
          if (title == 'Seamless Patient Care')
            SizedBox(
              width: double.infinity,
              child: ElevatedButton(
                style: ElevatedButton.styleFrom(
                  backgroundColor: Colors.blue,
                  padding: const EdgeInsets.symmetric(vertical: 16),
                  shape: RoundedRectangleBorder(
                    borderRadius: BorderRadius.circular(12),
                  ),
                ),
                onPressed: () {
                  Navigator.push(
                    context,
                    MaterialPageRoute(builder: (context) => const Login()),
                  );
                },
                child: const Text(
                  'Get Started Now',
                  style: TextStyle(
                    fontSize: 18,
                    fontWeight: FontWeight.bold,
                    color: Colors.white,
                  ),
                ),
              ),
            ),
        ],
      ),
    );
  }
}
