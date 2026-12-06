
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1321.35 | 0.0526786 | 976.356ms | 3223 | 320 | 480.514 | 2326.18 | 0.104273 | 3.96824 | 16.1812 | 2.86302 | 0.00156202 | 4.84797e-05 | 9.69594e-07 | 1(Win) | true |
| simdjson (ondemand) | 1213.62 | 0.0994478 | 1003.16ms | 3223 | 640 | 4060.02 | 2532.67 | 0.0996593 | 4.31449 | 17.0768 | 2.75365 | 0.00363113 | 3.87837e-05 | 2.42398e-06 | 2(Loss) | true |
