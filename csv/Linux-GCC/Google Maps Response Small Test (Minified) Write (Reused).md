
----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15010.6 | 0.19442 | 30.5228ms | 4390 | 80 | 23.5239 | 278.913 | 0.183412 | 0.149584 | 1(Win) | true |
| simdjson (reflection) | 11210.8 | 0.0479405 | 40.0103ms | 4390 | 640 | 20.5134 | 373.445 | 0.00460263 | 0.204912 | 2(Loss) | true |
| Glaze | 3798.57 | 0.0316106 | 112.922ms | 4390 | 640 | 77.6845 | 1102.16 | 0.0457698 | 0.636 | 3(Loss) | true |
