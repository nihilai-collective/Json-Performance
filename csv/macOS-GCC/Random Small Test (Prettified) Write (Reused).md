
----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14927.9 | 1.23736 | 60.6792ms | 9255 | 4890 | 261732 | 591.261 | 0.293334 | 1(Win) | true |
| Glaze | 2389.61 | 0.989436 | 355.222ms | 9255 | 320 | 427391 | 3693.6 | 0.151384 | 2(Loss) | true |
| simdjson (reflection) | 303.272 | 0.282215 | 2970.53ms | 9255 | 2560 | 1.72698e+07 | 29103.4 | 1.57546 | 3(Loss) | true |
