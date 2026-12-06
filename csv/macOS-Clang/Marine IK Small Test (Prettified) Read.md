
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2055.1 | 0.0642479 | 856.65ms | 18245 | 30 | 887.689 | 8466.63 | 0.0303243 | 1(Win) | true |
| Jsonifier | 2001.42 | 0.159948 | 912.511ms | 18245 | 640 | 123750 | 8693.7 | 0.159944 | 2(Loss) | true |
| Glaze | 1211.48 | 0.0812883 | 1450.47ms | 18245 | 30 | 4089.15 | 14362.4 | 0.0788473 | 3(Loss) | true |
| simdjson (ondemand) | 1208.23 | 0.0798413 | 1448.87ms | 18245 | 40 | 5288.15 | 14401 | 0.00706017 | 4(Loss) | true |
