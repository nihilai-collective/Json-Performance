
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 16402.2 | 0.0438955 | 1028.94ms | 53331 | 2560 | 4742.82 | 3100.84 | 0.0470921 | 0.317881 | 1.51874 | 0.0984231 | 3.94573e-05 | 4.25556e-06 | 1.84578e-06 | 1(Win) | true |
| simdjson (stage-1) | 15428.2 | 0.0874136 | 1041.6ms | 53331 | 2560 | 21258.2 | 3296.59 | 0.0240366 | 0.337664 | 1.56376 | 0.0663029 | 3.24038e-05 | 2.55626e-06 | 4.39472e-08 | 2(Loss) | true |
