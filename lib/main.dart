import 'package:firebase_core/firebase_core.dart';
import 'package:flutter/foundation.dart';
import 'package:flutter/material.dart';
import 'package:healthcare/homepage.dart';
//import 'package:healthcare/page3login.dart';
//import 'package:healthcare/setupprofile.dart';
import 'firebase_options.dart';

Future<void> main() async {
  WidgetsFlutterBinding.ensureInitialized();
  if (kIsWeb) {
    await Firebase.initializeApp(
        options: FirebaseOptions(
            apiKey: "AIzaSyCl_JfVJmEkux1eGzlS-l4OxLhrk_WJi78",
            authDomain: "healthcareapp-361d0.firebaseapp.com",
            projectId: "healthcareapp-361d0",
            storageBucket: "healthcareapp-361d0.firebasestorage.app",
            messagingSenderId: "214751930233",
            appId: "1:214751930233:web:7b4e51d39b68bc985c31a8",
            measurementId: "G-8V0P86CPJ9"));
  } else {
    await Firebase.initializeApp(
      options: DefaultFirebaseOptions.currentPlatform,
    );
  }
  runApp(const MyApp());
}

class MyApp extends StatelessWidget {
  const MyApp({super.key});

  // This widget is the root of your application.
  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'RemoteHealthMonitor',
      debugShowCheckedModeBanner: false,
      home: HomePage(),
    );
  }
}
