
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1716.97 | 0.357233 | 282.149ms | 4390 | 4890 | 371037 | 2438.39 | 1.26789 | 1(Win) | true |
| Jsonifier (two-stage) | 1385.93 | 0.713507 | 332.256ms | 4390 | 80 | 37164.7 | 3020.8 | 1.50538 | 2(Loss) | true |
| Glaze | 1243.17 | 0.310577 | 396.184ms | 4390 | 2560 | 280057 | 3367.7 | 0.634368 | 3(Loss) | true |
| simdjson (reflection) | 1099.75 | 0.513816 | 432.232ms | 4390 | 2560 | 979485 | 3806.9 | 1.67459 | 4(Loss) | true |
| simdjson (ondemand) | 715.7 | 0.309018 | 595.035ms | 4390 | 2560 | 836517 | 5849.7 | 0.662514 | 5(Loss) | true |
