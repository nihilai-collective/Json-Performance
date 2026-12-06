
----
### Github Events Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 15459.8 | 0.126264 | 14.9427ms | 1996 | 1280 | 30.9374 | 123.128 | 0.406457 | 0.125696 | 1(Win) | true |
| simdjson (reflection) | 12154.4 | 0.350191 | 18.166ms | 1996 | 80 | 24.0631 | 156.613 | 0.24804 | 0.168969 | 2(Loss) | true |
| Glaze | 6627.69 | 0.095781 | 31.5974ms | 1996 | 320 | 24.2162 | 287.209 | 0.00544058 | 0.338496 | 3(Loss) | true |
