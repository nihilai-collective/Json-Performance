
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3676.82 | 0.0727202 | 214.623ms | 7932 | 80 | 179.069 | 2057.36 | 0.120761 | 0.664854 | 1(Win) | true |
| Jsonifier (two-stage) | 3614.08 | 0.0994753 | 214.343ms | 7932 | 40 | 173.404 | 2093.07 | 0.0258857 | 0.676699 | 2(Loss) | true |
| simdjson (reflection) | 2682.25 | 0.0901285 | 289.362ms | 7932 | 40 | 258.435 | 2820.22 | 0.128701 | 0.91452 | 3(Loss) | true |
| Glaze | 2358.99 | 0.0602708 | 328.763ms | 7932 | 80 | 298.825 | 3206.69 | 0.222295 | 1.04159 | 4(Loss) | true |
| simdjson (ondemand) | 1848.82 | 0.239295 | 411.36ms | 7932 | 1280 | 122702 | 4091.54 | 0.518041 | 1.33041 | 5(Loss) | true |
