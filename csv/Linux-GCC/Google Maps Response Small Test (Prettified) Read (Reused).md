
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3582.22 | 0.0730921 | 266.538ms | 9378 | 80 | 266.408 | 2496.65 | 0.050042 | 0.68409 | 1(Win) | true |
| Jsonifier (two-stage) | 3352.91 | 0.0834935 | 289.099ms | 9378 | 30 | 148.8 | 2667.4 | 0.147242 | 0.731165 | 2(Loss) | true |
| simdjson (reflection) | 3037.48 | 0.0994999 | 313.021ms | 9378 | 30 | 257.49 | 2944.4 | 0.0804432 | 0.807692 | 3(Loss) | true |
| Glaze | 2788.04 | 0.0551801 | 334.756ms | 9378 | 40 | 125.328 | 3207.82 | 0.270643 | 0.880724 | 4(Loss) | true |
| simdjson (ondemand) | 2664.36 | 0.14043 | 358.946ms | 9378 | 30 | 666.616 | 3356.73 | 0.0198566 | 0.922009 | 5(Loss) | true |
