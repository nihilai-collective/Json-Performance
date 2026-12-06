
----
### Twitter Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2914.29 | 0.226635 | 107.224ms | 2889 | 40 | 183.631 | 945.4 | 0.0952885 | 0.826125 | 1(Win) | true |
| Glaze | 2309.95 | 0.0780526 | 130.918ms | 2889 | 80 | 69.3353 | 1192.74 | 0.166912 | 1.04762 | 2(Loss) | true |
| Jsonifier (two-stage) | 2190.29 | 0.158499 | 136.203ms | 2889 | 160 | 636.015 | 1257.9 | 0.108433 | 1.10663 | 3(Loss) | true |
| simdjson (ondemand) | 1094.61 | 0.0746673 | 268.811ms | 2889 | 30 | 105.964 | 2517.03 | 0.0926159 | 2.23696 | 4(Loss) | true |
