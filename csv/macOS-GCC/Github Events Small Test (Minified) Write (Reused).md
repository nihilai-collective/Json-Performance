
----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13763.8 | 4.94425 | 17.3798ms | 1996 | 2560 | 119697 | 138.3 | 4.75207 | 1(Win) | true |
| simdjson (reflection) | 11344.1 | 4.41977 | 19.8881ms | 1996 | 2560 | 140807 | 167.8 | 2.56724 | 2(Loss) | true |
| Glaze | 3755.99 | 2.85272 | 58.4458ms | 1996 | 1280 | 267548 | 506.8 | 1.36 | 3(Loss) | true |
