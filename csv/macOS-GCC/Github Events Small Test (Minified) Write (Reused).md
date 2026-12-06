
----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15585.3 | 3.84424 | 14.9898ms | 1996 | 4890 | 107800 | 122.137 | 1.26386 | 1(Win) | true |
| simdjson (reflection) | 12039.9 | 3.31141 | 18.5042ms | 1996 | 4890 | 134033 | 158.102 | 4.08311 | 2(Loss) | true |
| Glaze | 3836.22 | 2.00198 | 52.639ms | 1996 | 2560 | 252623 | 496.2 | 0.567491 | 3(Loss) | true |
