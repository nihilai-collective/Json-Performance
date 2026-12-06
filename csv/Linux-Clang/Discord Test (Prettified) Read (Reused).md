
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3663.07 | 0.0361424 | 2652.09ms | 83958 | 30 | 1872.36 | 21858.3 | 0.231109 | 0.675128 | 1(Win) | true |
| Jsonifier (two-stage) | 3459.89 | 0.135815 | 2776.74ms | 83958 | 640 | 632229 | 23141.9 | 0.227584 | 0.714775 | 2(Loss) | true |
| Glaze | 2315.46 | 0.163648 | 3819.28ms | 83958 | 320 | 1.02475e+06 | 34580 | 0.167374 | 1.06844 | 3(Loss) | true |
| simdjson (ondemand) | 1341.35 | 0.373726 | 6428.49ms | 83958 | 40 | 1.99071e+06 | 59692.7 | 0.453905 | 1.84494 | 4(Loss) | true |
