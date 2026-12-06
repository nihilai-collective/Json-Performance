
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1899.65 | 0.0573576 | 7982.56ms | 124597 | 4890 | 6.2945e+06 | 62551.1 | 0.0956493 | 1(Win) | true |
| Jsonifier (two-stage) | 1756.76 | 0.148797 | 8498.85ms | 124597 | 160 | 1.62069e+06 | 67638.5 | 0.0715979 | 2(Loss) | true |
| Glaze | 1730.34 | 0.048134 | 8325.99ms | 124597 | 4890 | 5.34274e+06 | 68671.3 | 0.0390405 | 3(Loss) | true |
| simdjson (ondemand) | 1346.29 | 0.411127 | 5604.15ms | 124597 | 30 | 3.95014e+06 | 88261.1 | 0.0786544 | 4(Loss) | true |
