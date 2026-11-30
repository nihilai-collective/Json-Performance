
----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14495.1 | 0.0831591 | 35.0421ms | 4857 | 1280 | 90.3909 | 319.556 | 0.352758 | 0.156179 | 1(Win) | true |
| simdjson (reflection) | 9324.6 | 0.197892 | 51.1699ms | 4857 | 40 | 38.6538 | 496.75 | 0.137372 | 0.250494 | 2(Loss) | true |
| Glaze | 4371.32 | 0.118097 | 110.29ms | 4857 | 320 | 501.117 | 1059.63 | 0.108941 | 0.55167 | 3(Loss) | true |
