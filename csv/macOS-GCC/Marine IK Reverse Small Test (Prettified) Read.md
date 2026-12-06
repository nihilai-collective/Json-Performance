
----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1854.36 | 0.187594 | 949.564ms | 18245 | 1280 | 396597 | 9383.2 | 0.00852515 | 1(Win) | true |
| simdjson (reflection) | 1817.36 | 0.0976852 | 989.677ms | 18245 | 4890 | 427731 | 9574.19 | 0.43479 | 2(Loss) | true |
| Jsonifier | 1748.72 | 0.257856 | 1004.74ms | 18245 | 640 | 421288 | 9950 | 0.036194 | 3(Loss) | true |
| simdjson (ondemand) | 1388.63 | 0.160197 | 1268.42ms | 18245 | 1280 | 515745 | 12530.2 | 0.421197 | 4(Loss) | true |
| Glaze | 1317.17 | 0.141554 | 1367.47ms | 18245 | 1280 | 447571 | 13210 | 0.154667 | 5(Loss) | true |
