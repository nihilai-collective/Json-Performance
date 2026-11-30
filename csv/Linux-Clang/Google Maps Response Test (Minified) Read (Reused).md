
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2370.53 | 0.159377 | 517.095ms | 11812 | 2560 | 146842 | 4752.01 | 0.291084 | 1.03817 | 1(Win) | true |
| Jsonifier (two-stage) | 1844.18 | 0.228322 | 645.11ms | 11812 | 80 | 15560.6 | 6108.3 | 0.138962 | 1.33629 | 2(Loss) | true |
| Glaze | 1664.46 | 0.133127 | 724.61ms | 11812 | 4890 | 396953 | 6767.84 | 0.0714067 | 1.48062 | 3(Loss) | true |
| simdjson (ondemand) | 955.703 | 0.0923643 | 1232.87ms | 11812 | 40 | 4740.99 | 11786.9 | 0.140142 | 2.58371 | 4(Loss) | true |
