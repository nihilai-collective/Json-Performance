
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1589.14 | 1.26582 | 213.145ms | 3370 | 40 | 26214.4 | 2022.4 | 2.46914 | 1(Win) | true |
| Jsonifier (two-stage) | 1526.81 | 0.291366 | 208.031ms | 3370 | 4890 | 183939 | 2104.96 | 0.662746 | 2(Loss) | true |
| simdjson (reflection) | 1342.03 | 0.838214 | 277.434ms | 3370 | 640 | 257886 | 2394.8 | 0.349534 | 3(Loss) | true |
| Glaze | 1290.09 | 1.23521 | 256.236ms | 3370 | 320 | 303004 | 2491.2 | 1.01716 | 4(Loss) | true |
| simdjson (ondemand) | 1174.32 | 0.470723 | 285.279ms | 3370 | 4890 | 811564 | 2736.79 | 0.707767 | 5(Loss) | true |
