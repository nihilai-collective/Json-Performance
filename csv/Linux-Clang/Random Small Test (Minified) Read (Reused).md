
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2435.5 | 0.0902065 | 245.475ms | 5094 | 30 | 97.1264 | 1994.67 | 0.0317413 | 1.00342 | 1(Win) | true |
| Jsonifier (two-stage) | 2216.05 | 0.238722 | 323.875ms | 5094 | 30 | 821.614 | 2192.2 | 0.618058 | 1.10349 | 2(Loss) | true |
| Glaze | 1525.02 | 0.0291895 | 366.561ms | 5094 | 160 | 138.338 | 3185.54 | 0.122474 | 1.60967 | 3(Loss) | true |
| simdjson (ondemand) | 1034.44 | 0.101135 | 517.124ms | 5094 | 30 | 676.754 | 4696.27 | 0.0149032 | 2.37968 | 4(Loss) | true |
