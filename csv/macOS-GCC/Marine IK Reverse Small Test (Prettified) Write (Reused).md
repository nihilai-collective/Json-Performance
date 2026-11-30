
----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11884.2 | 0.505136 | 204.656ms | 24893 | 320 | 32582.5 | 1997.6 | 0.12 | 1(Win) | true |
| Glaze | 3437.18 | 0.252321 | 688.305ms | 24579 | 4890 | 1.4479e+06 | 6819.65 | 0.0403634 | 2(Loss) | true |
| simdjson (reflection) | 265.57 | 0.419881 | 8862.39ms | 24893 | 1280 | 1.80326e+08 | 89392 | 1.04901 | 3(Loss) | true |
