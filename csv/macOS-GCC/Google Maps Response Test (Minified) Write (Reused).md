
----
### Google Maps Response Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9565.9 | 1.31904 | 122.332ms | 11812 | 640 | 154415 | 1177.6 | 3.22156 | 1(Win) | true |
| simdjson (reflection) | 8574.77 | 0.526547 | 136.302ms | 11812 | 4890 | 233983 | 1313.71 | 0.00871798 | 2(Loss) | true |
| Glaze | 1860.12 | 0.193115 | 612.545ms | 11812 | 4890 | 668811 | 6055.94 | 0.344841 | 3(Loss) | true |
