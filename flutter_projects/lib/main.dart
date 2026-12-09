import 'package:flutter/material.dart';
import 'services/esp32_service.dart';
import 'services/dll_service.dart';
import 'widgets/connection_section.dart';
import 'widgets/uds_controls.dart';
import 'widgets/attack_configuration_section.dart';
import 'widgets/experiment_controls.dart';
import 'widgets/sequence_perturbation_dialog.dart';

void main() => runApp(MyApp());

class MyApp extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      home: Scaffold(
        appBar: AppBar(title: Text("ESP32 CAN Logger")), 
        body: UDSControl(),
      ),
    );
  }
}

class UDSControl extends StatefulWidget {
  @override
  _UDSControlState createState() => _UDSControlState();
}

class _UDSControlState extends State<UDSControl> {
  TextEditingController ipController = TextEditingController();
  TextEditingController logController = TextEditingController();
  
  bool isRunning = false;
  bool isExperimentConfigured = false;
  bool isExperimentRunning = false;
  bool isLoading = false;

  final DllService dllService = DllService();

  Esp32Service get esp32Service {
    return Esp32Service(ip: ipController.text.trim());
  }

  // Envio de requisições UDS
  Future<void> startUDSRequests() async {
    try {
      final response = await esp32Service.startUDSRequests();

      if (!mounted) return;

      if (response.statusCode == 200) {
        setState(() {
          isRunning = true;
        });
      }
    } catch (e) {
      if (!mounted) return;

      setState(() {
        logController.text += '\n[UDS]: Erro: $e';
      });
    }
  }

  // Parar envio de requisições UDS
  Future<void> stopUDSRequests() async {
    try {
      final response = await esp32Service.stopUDSRequests();

      if (!mounted) return;

      if (response.statusCode == 200) {
        setState(() {
          isRunning = false;
        });
      }
    } catch (e) {
      if (!mounted) return;

      setState(() {
        logController.text += '\n[UDS]: Erro: $e';
      });
    }
  }

  Future<void> restartFlash() async {
    try {
      final response = await esp32Service.restartFlash();

      if (!mounted) return;

      setState(() {
        logController.text += response.statusCode == 200
            ? '\n[Flash]: Restart enviado'
            : '\n[Flash]: Erro ${response.statusCode}';
      });
    } catch (e) {
      if (!mounted) return;

      setState(() {
        logController.text += '\n[Flash]: Erro: $e';
      });
    }
  }

  // Função que faz a chamada ao servidor quando a condição é atendida.
  Future<void> callServerFunction(String extractedData) async {
    try {
      final response =
          await dllService.callServerFunction(extractedData);

      if (!mounted) return;

      setState(() {
        logController.text +=
            '\n[DLL Response]: ${response.body}';
      });
    } catch (e) {
      if (!mounted) return;

      setState(() {
        logController.text += '\n[DLL]: Erro: $e';
      });
    }
  }

  Future<void> startExperiment() async {
    if (!isExperimentConfigured || isLoading) return;

    setState(() => isLoading = true);

    try {
      final response = await esp32Service.startExperiment();

      if (!mounted) return;

      setState(() {
        if (response.statusCode == 200) {
          isExperimentRunning = true;
          logController.text += '\n[Experiment]: Attack started';
        } else {
          logController.text +=
              '\n[Experiment]: Start failed (${response.statusCode})';
        }
      });
    } catch (e) {
      if (!mounted) return;

      setState(() {
        logController.text += '\n[Experiment]: Erro: $e';
      });
    } finally {
      if (mounted) {
        setState(() => isLoading = false);
      }
    }
  }

  Future<void> stopExperiment() async {
    if (!isExperimentRunning || isLoading) return;

    setState(() => isLoading = true);

    try {
      final response = await esp32Service.stopExperiment();

      if (!mounted) return;

      setState(() {
        if (response.statusCode == 200) {
          isExperimentRunning = false;
          logController.text += '\n[Experiment]: Attack stopped';
        } else {
          logController.text +=
              '\n[Experiment]: Stop failed (${response.statusCode})';
        }
      });
    } catch (e) {
      if (!mounted) return;

      setState(() {
        logController.text += '\n[Experiment]: Erro: $e';
      });
    } finally {
      if (mounted) {
        setState(() => isLoading = false);
      }
    }
  }


  Future<void> openSequencePerturbationDialog() async {
    if (isExperimentRunning) return;

    final result = await showDialog<bool>(
      context: context,
      barrierDismissible: false,
      builder: (context) => SequencePerturbationDialog(
        esp32Service: esp32Service,
      ),
    );

    if (!mounted) return;

    if (result == true) {
      setState(() {
        isExperimentConfigured = true;
      });
    }
  }

  //---------------------------------------
  // UI do APP
  //---------------------------------------
  
  @override
  Widget build(BuildContext context) {
    return SingleChildScrollView(
      padding: const EdgeInsets.all(20),
      child: Column(
        crossAxisAlignment: CrossAxisAlignment.stretch,
        children: [
          ConnectionSection(
            controller: ipController,
          ),

          const SizedBox(height: 25),

          UdsControls(
            isRunning: isRunning,
            onStart: startUDSRequests,
            onStop: stopUDSRequests,
            onStartFlash: restartFlash,
          ),

          const SizedBox(height: 25),
          const Divider(),
          const SizedBox(height: 15),

          AttackConfigurationSection(
            isConfigured: isExperimentConfigured,
            onConfigure: openSequencePerturbationDialog,
          ),

          const SizedBox(height: 25),
          const Divider(),
          const SizedBox(height: 15),

          ExperimentControls(
            isConfigured: isExperimentConfigured,
            isRunning: isExperimentRunning,
            isLoading: isLoading,
            onStart: startExperiment,
            onStop: stopExperiment,
          ),
        ],
      ),
    );
  }

}
