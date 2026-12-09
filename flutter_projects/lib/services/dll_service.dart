import 'package:http/http.dart' as http;

class DllService {
  final String serverIp;
  final int port;
  final Duration timeout;

  DllService({
    this.serverIp = '192.168.10.6',
    this.port = 5138,
    this.timeout = const Duration(seconds: 5),
  });

  Uri get _baseUri => Uri.parse('http://$serverIp:$port');

  Future<http.Response> callServerFunction(
    String extractedData,
  ) async {
    final bytes = extractedData.trim().split(RegExp(r'\s+'));

    if (bytes.length < 2) {
      throw ArgumentError(
        'São necessários pelo menos dois bytes para chamar a DLL.',
      );
    }

    final uri = _baseUri.replace(
      path: '/dll/execute_function',
      queryParameters: {
        'data1': bytes[0],
        'data2': bytes[1],
      },
    );

    return http.get(uri).timeout(timeout);
  }
}
