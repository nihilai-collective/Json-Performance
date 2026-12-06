
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2073.41 | 0.326907 | 246.224ms | 4390 | 640 | 27886.1 | 2019.2 | 0.039604 | 1(Win) | true |
| Jsonifier (two-stage) | 1563.58 | 0.532261 | 310.344ms | 4390 | 1280 | 259986 | 2677.6 | 0.0897129 | 2(Loss) | true |
| Glaze | 1302.06 | 0.277366 | 370.09ms | 4390 | 2560 | 203618 | 3215.4 | 0.405946 | 3(Loss) | true |
| simdjson (reflection) | 1246.91 | 0.818611 | 380.462ms | 4390 | 320 | 241748 | 3357.6 | 0.0238322 | 4(Loss) | true |
| simdjson (ondemand) | 885.362 | 0.168793 | 528.26ms | 4390 | 4890 | 311535 | 4728.72 | 0.0555026 | 5(Loss) | true |
