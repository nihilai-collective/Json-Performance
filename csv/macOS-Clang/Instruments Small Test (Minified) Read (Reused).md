
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2894.14 | 0.638909 | 180.222ms | 4669 | 40 | 3864.97 | 1538.53 | 0.294327 | 1(Win) | true |
| Jsonifier (two-stage) | 1601.17 | 0.28322 | 280.557ms | 4669 | 4890 | 303340 | 2780.91 | 1.13533 | 2(Loss) | true |
| Glaze | 1564.07 | 0.224922 | 328.13ms | 4669 | 40 | 1640.06 | 2846.88 | 0.037775 | 3(Loss) | true |
| simdjson (ondemand) | 669.442 | 0.11014 | 711.143ms | 4669 | 30 | 1610.03 | 6651.37 | 0.000501148 | 4(Loss) | true |
