
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3205.68 | 0.0605831 | 151.507ms | 4669 | 640 | 453.2 | 1389 | 0.052786 | 1(Win) | true |
| Jsonifier (two-stage) | 1989.8 | 0.053522 | 237.628ms | 4669 | 320 | 459.033 | 2237.77 | 0.0700127 | 2(Loss) | true |
| Glaze | 1658.75 | 0.174922 | 286.713ms | 4669 | 40 | 881.933 | 2684.38 | 0.168284 | 3(Loss) | true |
| simdjson (ondemand) | 671.953 | 0.0653697 | 677.377ms | 4669 | 4890 | 91755.5 | 6626.51 | 0.0709651 | 4(Loss) | true |
