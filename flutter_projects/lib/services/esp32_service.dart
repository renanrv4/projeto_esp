import 'dart:convert';
import 'package:http/http.dart' as http;

import '../models/experiment_config.dart';
import '../models/sequence_perturbation_config.dart';

class Esp32Service {
  final String ip;
  final Duration timeout;

  Esp32Service({
    required this.ip,
    this.timeout = const Duration(seconds: 5),
  });

  Uri get _baseUri => Uri.parse('http://$ip');

  Future<http.Response> _get( String path, { Map<String, String>? queryParameters, }) async {
    final uri = _baseUri.replace(
      path: path,
      queryParameters: queryParameters,
    );

    return http.get(uri).timeout(timeout);
  }

  Future<http.Response> _post( String path, { Map<String, dynamic>? body, }) async {
    final uri = _baseUri.resolve(path);
    return http.post(
      uri,
      headers: {
        'Content-Type': 'application/json',
      },
      body: body == null ? null : jsonEncode(body),
    ).timeout(timeout);
  }

  // --------------------------------------------------
  // UDS
  // --------------------------------------------------

  Future<http.Response> startUDSRequests() {
    return _get('/start');
  }

  Future<http.Response> stopUDSRequests() {
    return _get('/stop');
  }

  // --------------------------------------------------
  // Flash
  // --------------------------------------------------

  Future<http.Response> restartFlash() {
    return _get('/start_flash');
  }

  // --------------------------------------------------
  // Configuração e execução de experimentos
  // --------------------------------------------------

  Future<http.Response> configureSequencePerturbation({
    required ExperimentConfig experiment,
    required SequencePerturbationConfig attack,
  }) {
    return _post(
      '/experiment/configure',
      body: {
        ...experiment.toJson(),
        ...attack.toJson(),
      },
    );
  }

  Future<http.Response> startExperiment() {
    return _post('/experiment/start');
  }

  Future<http.Response> stopExperiment() {
    return _post('/experiment/stop');
  }
}
