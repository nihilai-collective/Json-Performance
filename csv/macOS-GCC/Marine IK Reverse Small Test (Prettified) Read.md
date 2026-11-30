
----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 1808 | 0.19548 | 985.311ms | 18245 | 1280 | 453010 | 9623.8 | 0.135264 | 1(Win) | true |
| simdjson (reflection) STATISTICAL TIE | 1710.6 | 0.692498 | 1075.86ms | 18245 | 30 | 148850 | 10171.7 | 0.996678 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1708.41 | 0.428894 | 1029.36ms | 18245 | 320 | 610599 | 10184.8 | 0.102217 | 2(Tie) | true |
| Glaze | 1342.08 | 0.129867 | 1316.65ms | 18245 | 1280 | 362859 | 12964.8 | 0.0277598 | 4(Loss) | true |
| simdjson (ondemand) | 1264.62 | 0.216723 | 1386.62ms | 18245 | 4890 | 4.34794e+06 | 13758.9 | 0.544963 | 5(Loss) | true |
