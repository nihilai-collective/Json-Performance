
----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 30669.3 | 0.0903301 | 38.7154ms | 11521 | 320 | 33.511 | 358.25 | 0.061098 | 0.0746797 | 1(Win) | true |
| Glaze | 5957.95 | 0.056641 | 187.454ms | 11521 | 80 | 87.2847 | 1844.14 | 0.034581 | 0.409617 | 2(Loss) | true |
| simdjson (reflection) | 572.583 | 0.229806 | 1934.66ms | 11521 | 320 | 622268 | 19189 | 0.21525 | 4.31803 | 3(Loss) | true |
