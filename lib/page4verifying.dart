import 'dart:async';
import 'package:flutter/material.dart';
import 'package:healthcare/setupprofile.dart';
//import 'package:healthmonitoringapp/page2.dart';
import 'package:permission_handler/permission_handler.dart'; // For handling permissions

class Secondpage extends StatefulWidget {
  const Secondpage({super.key});

  @override
  _SecondpageScreenState createState() => _SecondpageScreenState();
}

class _SecondpageScreenState extends State<Secondpage>
    with TickerProviderStateMixin {
  late AnimationController _controller;
  late Animation<double> _fadeAnimation;
  late Animation<double> _slideAnimation;
  String statusMessage = "Initializing...";
  int currentStep = 0;

  final List<Map<String, dynamic>> steps = [
    {"message": "Verifying credentials", "icon": Icons.verified_user_outlined},
    {
      "message": "Requesting health data access",
      "icon": Icons.health_and_safety_outlined
    },
  ];

  @override
  void initState() {
    super.initState();
    _setupAnimations();
    _navigateThroughSteps();
  }

  void _setupAnimations() {
    _controller = AnimationController(
      vsync: this,
      duration: const Duration(milliseconds: 1500),
    );

    _fadeAnimation = Tween<double>(begin: 0.0, end: 1.0).animate(
      CurvedAnimation(parent: _controller, curve: Curves.easeOut),
    );

    _slideAnimation = Tween<double>(begin: 50.0, end: 0.0).animate(
      CurvedAnimation(parent: _controller, curve: Curves.easeOutCubic),
    );

    _controller.forward();
  }

  void _showError(String message) {
    if (!mounted) return;

    ScaffoldMessenger.of(context).showSnackBar(
      SnackBar(
        content: Text(message),
        backgroundColor: Colors.blue[900],
        duration: const Duration(seconds: 3),
        action: SnackBarAction(
          label: 'Dismiss',
          textColor: Colors.white,
          onPressed: () {
            ScaffoldMessenger.of(context).hideCurrentSnackBar();
          },
        ),
      ),
    );
  }

  Future<void> _navigateThroughSteps() async {
    for (int i = 0; i < steps.length; i++) {
      setState(() {
        currentStep = i;
        statusMessage = steps[i]["message"] ?? "Processing...";
      });

      if (i == 1) {
        // Request health data access (e.g., sensors, camera, etc.)
        final status = await Permission.sensors.request();
        if (!status.isGranted) {
          _showError("Health data access is required for full functionality.");
        }
      }

      await Future.delayed(const Duration(seconds: 2));
    }

    Navigator.pushReplacement(
      context,
      PageRouteBuilder(
        pageBuilder: (context, animation, secondaryAnimation) => Setup(),
        transitionsBuilder: (context, animation, secondaryAnimation, child) {
          return FadeTransition(opacity: animation, child: child);
        },
        transitionDuration: const Duration(milliseconds: 500),
      ),
    );
  }

  @override
  void dispose() {
    _controller.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      body: Container(
        decoration: BoxDecoration(
          gradient: LinearGradient(
            begin: Alignment.topLeft,
            end: Alignment.bottomRight,
            colors: [
              Colors.blue[900]!, // Dark blue
              Colors.blue[900]!.withOpacity(0.8), // Slightly transparent
              Colors.blue[900]!.withOpacity(0.6), // More transparent
            ],
          ),
        ),
        child: SafeArea(
          child: AnimatedBuilder(
            animation: _controller,
            builder: (context, child) {
              return Transform.translate(
                offset: Offset(0, _slideAnimation.value),
                child: Opacity(
                  opacity: _fadeAnimation.value,
                  child: Padding(
                    padding: const EdgeInsets.symmetric(horizontal: 24.0),
                    child: Column(
                      mainAxisAlignment: MainAxisAlignment.center,
                      children: [
                        Container(
                          decoration: BoxDecoration(
                            shape: BoxShape.circle,
                            boxShadow: [
                              BoxShadow(
                                color: Colors.black.withOpacity(0.2),
                                blurRadius: 20,
                                offset: const Offset(0, 10),
                              ),
                            ],
                          ),
                          child: ClipOval(
                            child: Image.asset(
                              'lib/assets/logo/health_logo.png', // Replace with your health-related logo
                              height: 120,
                              width: 120,
                              fit: BoxFit.cover,
                              errorBuilder: (context, error, stackTrace) {
                                return Container(
                                  height: 120,
                                  width: 120,
                                  decoration: BoxDecoration(
                                    color: Colors.white.withOpacity(0.2),
                                    shape: BoxShape.circle,
                                  ),
                                  child: Icon(
                                    Icons
                                        .monitor_heart_outlined, // Health-related icon
                                    size: 60,
                                    color: Colors.white.withOpacity(0.8),
                                  ),
                                );
                              },
                            ),
                          ),
                        ),
                        const SizedBox(height: 32),
                        Text(
                          "HEALTH MONITOR",
                          style: TextStyle(
                              fontSize: 28,
                              fontWeight: FontWeight.w600,
                              color: Colors.white,
                              letterSpacing: 1.2),
                        ),
                        const SizedBox(height: 48),
                        Column(
                          children: List.generate(steps.length, (index) {
                            final isActive = index <= currentStep;
                            final isCompleted = index < currentStep;
                            return Padding(
                              padding:
                                  const EdgeInsets.symmetric(vertical: 8.0),
                              child: AnimatedOpacity(
                                duration: const Duration(milliseconds: 300),
                                opacity: isActive ? 1.0 : 0.5,
                                child: Container(
                                  padding: const EdgeInsets.symmetric(
                                      horizontal: 16, vertical: 12),
                                  decoration: BoxDecoration(
                                    color: isActive
                                        ? Colors.white.withOpacity(0.15)
                                        : Colors.transparent,
                                    borderRadius: BorderRadius.circular(12),
                                  ),
                                  child: Row(
                                    children: [
                                      Container(
                                        padding: const EdgeInsets.all(8),
                                        decoration: BoxDecoration(
                                          color: isCompleted
                                              ? Colors.blue.withOpacity(0.2)
                                              : Colors.white.withOpacity(0.1),
                                          shape: BoxShape.circle,
                                        ),
                                        child: Icon(
                                            isCompleted
                                                ? Icons.check
                                                : steps[index]["icon"],
                                            color: Colors.white,
                                            size: 20),
                                      ),
                                      const SizedBox(width: 16),
                                      Text(
                                        steps[index]["message"] ?? "",
                                        style: const TextStyle(
                                            color: Colors.white,
                                            fontSize: 16,
                                            fontWeight: FontWeight.w500),
                                      ),
                                    ],
                                  ),
                                ),
                              ),
                            );
                          }),
                        ),
                        const SizedBox(height: 48),
                        SizedBox(
                          width: 40,
                          height: 40,
                          child: CircularProgressIndicator(
                            strokeWidth: 3,
                            valueColor: AlwaysStoppedAnimation<Color>(
                              Colors.white.withOpacity(0.9),
                            ),
                          ),
                        ),
                      ],
                    ),
                  ),
                ),
              );
            },
          ),
        ),
      ),
    );
  }
}
