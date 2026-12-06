
----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12807.9 | 0.254406 | 3603.08ms | 475954 | 160 | 1.30062e+06 | 35439.5 | 0.00340381 | 0.193096 | 1(Win) | true |
| simdjson (reflection) | 10067.1 | 0.0698953 | 4524.65ms | 475954 | 4890 | 4.85655e+06 | 45088 | 0.0427971 | 0.245758 | 2(Loss) | true |
| Glaze | 7100.49 | 0.130807 | 6456.08ms | 475954 | 640 | 4.475e+06 | 63925.9 | 0.000168653 | 0.348502 | 3(Loss) | true |
