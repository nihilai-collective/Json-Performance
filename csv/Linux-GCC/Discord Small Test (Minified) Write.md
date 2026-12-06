
----
### Discord Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11872.3 | 0.0931459 | 41.6116ms | 4857 | 320 | 42.2617 | 390.153 | 0.140366 | 0.193796 | 1(Win) | true |
| simdjson (reflection) | 8560.51 | 0.035288 | 57.5552ms | 4857 | 1280 | 46.666 | 541.089 | 0.327668 | 0.274975 | 2(Loss) | true |
| Glaze | 3729.6 | 0.0677601 | 127.609ms | 4857 | 640 | 453.251 | 1241.95 | 0.113231 | 0.649416 | 3(Loss) | true |
