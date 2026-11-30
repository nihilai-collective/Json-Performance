
----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 9475.99 | 0.136674 | 7158.63ms | 631514 | 640 | 4.8291e+06 | 63556.3 | 0.00129805 | 0.529012 | 2.7258 | 0.322801 | 0.00068771 | 5.86661e-05 | 5.57193e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 9351.28 | 0.0947613 | 7170.27ms | 631514 | 1280 | 4.76756e+06 | 64403.9 | 0.225153 | 0.530065 | 2.72581 | 0.322797 | 0.000686355 | 9.09199e-05 | 8.92449e-06 | 2(Loss) | true |
| simdjson (ondemand) | 8199.05 | 0.0871008 | 8124ms | 631514 | 320 | 1.30988e+06 | 73454.6 | 0.0391125 | 0.616096 | 2.90711 | 0.296111 | 0.000609725 | 0.00120972 | 8.35294e-06 | 3(Loss) | true |
| Glaze | 4029.07 | 0.0398701 | 8016.79ms | 631514 | 2560 | 9.09266e+06 | 149478 | 0.119126 | 1.24986 | 5.34914 | 0.945107 | 0.00132524 | 6.29953e-05 | 7.86676e-06 | 4(Loss) | true |
