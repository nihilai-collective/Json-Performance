
----
### Twitter Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 9797.98 | 4.41038 | 30.2881ms | 2963 | 1280 | 207086 | 288.4 | 0.980392 | 1(Win) | true |
| simdjson (reflection) | 8640.31 | 2.07729 | 36.0151ms | 2963 | 4890 | 225689 | 327.041 | 2.11275 | 2(Loss) | true |
| Glaze | 3162.19 | 1.98072 | 92.4731ms | 2963 | 320 | 100250 | 893.6 | 0.0896057 | 3(Loss) | true |
