
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2476.43 | 0.0852631 | 843.927ms | 18245 | 4890 | 175496 | 7026.17 | 0.0251846 | 1(Win) | true |
| Jsonifier | 2412.44 | 0.0718932 | 862.069ms | 18245 | 4890 | 131480 | 7212.52 | 0.101512 | 2(Loss) | true |
| simdjson (ondemand) | 1371.13 | 0.0365525 | 1411.14ms | 18245 | 160 | 3442.61 | 12690.1 | 0.00886593 | 3(Loss) | true |
| Glaze | 1361.01 | 0.0648244 | 1471.47ms | 18245 | 80 | 5494.56 | 12784.5 | 0.213015 | 4(Loss) | true |
