
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2031.75 | 0.111941 | 860.479ms | 18245 | 4890 | 449405 | 8563.96 | 0.558441 | 1(Win) | true |
| Jsonifier | 1978.73 | 0.191437 | 924.235ms | 18245 | 1280 | 362723 | 8793.4 | 0.0568285 | 2(Loss) | true |
| simdjson (reflection) | 1804 | 0.131411 | 978.63ms | 18245 | 2560 | 411259 | 9645.1 | 0.473978 | 3(Loss) | true |
| simdjson (ondemand) | 1354.81 | 0.0969887 | 1297.4ms | 18245 | 2560 | 397205 | 12843 | 0.139958 | 4(Loss) | true |
| Glaze | 1321.91 | 0.0781783 | 1328.25ms | 18245 | 4890 | 517806 | 13162.6 | 0.0816649 | 5(Loss) | true |
