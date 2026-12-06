
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2213.17 | 0.0524904 | 579.424ms | 11579 | 30 | 205.776 | 4989.5 | 0.20619 | 1.11269 | 1(Win) | true |
| Jsonifier (two-stage) | 2189.27 | 0.0677608 | 586.748ms | 11579 | 30 | 350.447 | 5043.97 | 0.0132189 | 1.12466 | 2(Loss) | true |
| simdjson (reflection) | 1838.82 | 0.0935597 | 684.732ms | 11579 | 30 | 947.03 | 6005.27 | 0.00222022 | 1.34036 | 3(Loss) | true |
| simdjson (ondemand) | 1796.75 | 0.167429 | 702.714ms | 11579 | 2560 | 271060 | 6145.86 | 0.0369333 | 1.37184 | 4(Loss) | true |
| Glaze | 1627.93 | 0.0339084 | 739.388ms | 11579 | 40 | 211.615 | 6783.23 | 0.0781956 | 1.51455 | 5(Loss) | true |
