
----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 20216.5 | 0.0354125 | 26.5786ms | 5094 | 30 | 0.217241 | 240.3 | 0.0138696 | 0.109043 | 1(Win) | true |
| simdjson (reflection) | 12698.5 | 0.0588522 | 41.029ms | 5094 | 320 | 16.2214 | 382.566 | 0.134599 | 0.181338 | 2(Loss) | true |
| Glaze | 3023.47 | 0.288321 | 123.098ms | 5094 | 30 | 643.84 | 1606.77 | 0.164159 | 0.803874 | 3(Loss) | true |
