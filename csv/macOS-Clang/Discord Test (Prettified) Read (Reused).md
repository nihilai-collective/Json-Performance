
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2706.07 | 0.161136 | 3124.49ms | 83958 | 320 | 727413 | 29588.6 | 0.00953614 | 1(Win) | true |
| Jsonifier (two-stage) | 2436.74 | 0.29679 | 3491.97ms | 83958 | 160 | 1.52168e+06 | 32858.8 | 0.349908 | 2(Loss) | true |
| Glaze | 2029.89 | 0.574793 | 4131.79ms | 83958 | 160 | 8.22473e+06 | 39444.7 | 0.246367 | 3(Loss) | true |
| simdjson (ondemand) | 1210.44 | 0.0591183 | 6966.57ms | 83958 | 2560 | 3.91491e+06 | 66148.3 | 0.0197459 | 4(Loss) | true |
