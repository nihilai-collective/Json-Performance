
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3284.59 | 0.0486156 | 5589.01ms | 183677 | 4890 | 3.28706e+06 | 53330.3 | 0.012966 | 1(Win) | true |
| Jsonifier (two-stage) | 2770.21 | 0.270274 | 7017.74ms | 183677 | 80 | 2.3366e+06 | 63232.9 | 0.147748 | 2(Loss) | true |
| Glaze | 2079.77 | 0.0602901 | 8961.72ms | 183677 | 2560 | 6.60101e+06 | 84224.6 | 0.424563 | 3(Loss) | true |
| simdjson (ondemand) | 1173.33 | 0.044705 | 7830.99ms | 183677 | 2560 | 1.14031e+07 | 149292 | 0.110757 | 4(Loss) | true |
