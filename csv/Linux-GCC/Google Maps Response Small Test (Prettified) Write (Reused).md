
----
### Google Maps Response Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 28767.5 | 0.207394 | 40.9471ms | 11521 | 30 | 18.823 | 381.933 | 0 | 0.0796603 | 1(Win) | true |
| Glaze | 5963.08 | 0.0886257 | 187.501ms | 11521 | 40 | 106.664 | 1842.55 | 0.121964 | 0.408695 | 2(Loss) | true |
| simdjson (reflection) | 555.214 | 0.0934832 | 2065.01ms | 11521 | 30 | 10267.1 | 19789.3 | 0.240628 | 4.45301 | 3(Loss) | true |
