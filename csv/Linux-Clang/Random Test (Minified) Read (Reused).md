
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1504.9 | 0.136022 | 9262.07ms | 461466 | 30 | 4.74684e+06 | 292436 | 0.0374756 | 3.35703 | 16.6542 | 2.99695 | 0.00425846 | 0.016668 | 0.00010221 | 1(Win) | true |
| simdjson (ondemand) | 1195.96 | 0.0820653 | 5573.2ms | 461466 | 640 | 5.83641e+07 | 367979 | 0.0395038 | 4.19771 | 17.976 | 2.98709 | 0.00945371 | 0.0265677 | 1.58598e-05 | 2(Loss) | true |
