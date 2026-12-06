
----
### Twitter Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17891.1 | 0.0473675 | 25.2683ms | 4300 | 2560 | 30.1761 | 229.209 | 0.021819 | 0.122237 | 1(Win) | true |
| Glaze | 4677.54 | 0.0561901 | 91.6245ms | 4300 | 160 | 38.8277 | 876.7 | 0.187852 | 0.512874 | 2(Loss) | true |
| simdjson (reflection) | 601.737 | 0.0977373 | 660.315ms | 4300 | 30 | 1330.96 | 6814.93 | 0.202416 | 4.0973 | 3(Loss) | true |
