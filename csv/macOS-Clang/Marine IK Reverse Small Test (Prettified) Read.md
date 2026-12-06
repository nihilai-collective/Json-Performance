
----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1906.54 | 0.0860285 | 931.064ms | 18245 | 30 | 1849.27 | 9126.37 | 0.0456344 | 1(Win) | true |
| Jsonifier | 1747.69 | 0.0736004 | 999.643ms | 18245 | 4890 | 262560 | 9955.88 | 0.0335881 | 2(Loss) | true |
| simdjson (ondemand) | 1214.33 | 0.0432803 | 1484.81ms | 18245 | 80 | 3076.68 | 14328.7 | 0.0112549 | 3(Loss) | true |
| Glaze | 1206.05 | 0.251068 | 1457.68ms | 18245 | 320 | 419846 | 14427.1 | 0.106814 | 4(Loss) | true |
