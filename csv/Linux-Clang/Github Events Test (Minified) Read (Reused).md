
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2392.52 | 0.138893 | 2674.77ms | 53331 | 2560 | 2.23176e+06 | 21258.1 | 1.13908 | 1.03346 | 1(Win) | true |
| Jsonifier (two-stage) | 1909.31 | 0.0902986 | 3237.66ms | 53331 | 4890 | 2.82928e+06 | 26638.1 | 0.275469 | 1.29522 | 2(Loss) | true |
| Glaze | 1747.53 | 0.551086 | 3564.48ms | 53331 | 40 | 1.02898e+06 | 29104.1 | 0.0829895 | 1.4154 | 3(Loss) | true |
| simdjson (ondemand) | 1062.67 | 0.118506 | 5399.98ms | 53331 | 2560 | 8.23545e+06 | 47861.1 | 0.292452 | 2.32832 | 4(Loss) | true |
