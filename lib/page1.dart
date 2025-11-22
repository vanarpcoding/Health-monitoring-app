import 'package:flutter/material.dart';
import 'package:healthcare/page2.dart';
//import 'package:healthmonitoringapp/page2.dart';
//import 'package:healthmonitoringapp/intro.dart';
import 'dart:async';

//import 'package:healthmonitoringapp/page3login.dart';

class SplashScreen extends StatefulWidget {
  const SplashScreen({super.key});

  @override
  _SplashScreenState createState() => _SplashScreenState();
}

class _SplashScreenState extends State<SplashScreen> {
  @override
  void initState() {
    super.initState();
    Timer(Duration(seconds: 4), () {
      Navigator.pushReplacement(
        context,
        MaterialPageRoute(builder: (context) => intro()),
      );
    });
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      body: Container(
        decoration: BoxDecoration(
          gradient: LinearGradient(
            begin: Alignment.topCenter,
            end: Alignment.bottomCenter,
            colors: [
              Colors.blue[900]!, // Darker blue at the top
              Colors.blue[400]!, // Lighter blue towards the bottom
            ],
          ),
        ),
        child: Center(
          child: Column(
            mainAxisAlignment: MainAxisAlignment.center,
            children: [
              // Replaced Image.asset with an ECG-like heart icon
              Icon(
                Icons
                    .monitor_heart, // Use this for an ECG-like icon (Flutter 2.5+)
                // Alternatively, use Icons.favorite for a simpler heart
                size: 100.0, // Matches the original asset size
                color: Colors.white, // Matches the original color
              ),
              SizedBox(height: 20),
              Text(
                'RemoHealth',
                style: TextStyle(
                  fontSize: 24,
                  fontWeight: FontWeight.bold,
                  color: Colors.white,
                ),
              ),
            ],
          ),
        ),
      ),
    );
  }
}
