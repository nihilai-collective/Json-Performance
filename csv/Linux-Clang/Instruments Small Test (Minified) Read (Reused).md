
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3582.62 | 0.0740382 | 134.519ms | 4669 | 80 | 67.7403 | 1242.86 | 0.061388 | 0.676767 | 1(Win) | true |
| Jsonifier (two-stage) | 2564.61 | 0.199398 | 183.119ms | 4669 | 4890 | 58607.7 | 1736.21 | 0.409043 | 0.950502 | 2(Loss) | true |
| Glaze | 1796.41 | 0.0602551 | 260.949ms | 4669 | 80 | 178.45 | 2478.68 | 0.0786092 | 1.36359 | 3(Loss) | true |
| simdjson (ondemand) | 627.765 | 0.146394 | 712.828ms | 4669 | 2560 | 276020 | 7092.95 | 0.195027 | 3.92853 | 4(Loss) | true |
