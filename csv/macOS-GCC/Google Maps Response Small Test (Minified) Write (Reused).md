
----
### Google Maps Response Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9950.38 | 1.73793 | 45.5721ms | 4390 | 4890 | 261470 | 420.751 | 1.23939 | 1(Win) | true |
| simdjson (reflection) | 9071.79 | 2.19883 | 50.2159ms | 4390 | 2560 | 263614 | 461.5 | 0.676265 | 2(Loss) | true |
| Glaze | 1996.58 | 0.229871 | 222.614ms | 4390 | 4890 | 113614 | 2096.9 | 0.14789 | 3(Loss) | true |
