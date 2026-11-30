
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2570.24 | 0.154513 | 4095.29ms | 108313 | 1280 | 4.93576e+06 | 40189 | 0.902475 | 0.962587 | 1(Win) | true |
| Jsonifier (two-stage) | 2276.03 | 0.0940272 | 4526.04ms | 108313 | 2560 | 4.66179e+06 | 45384 | 0.271198 | 1.08698 | 2(Loss) | true |
| Glaze | 1552.59 | 0.25453 | 6651.3ms | 108313 | 320 | 9.17648e+06 | 66530.9 | 0.0508574 | 1.59391 | 3(Loss) | true |
| simdjson (ondemand) | 606.853 | 0.10354 | 8769.87ms | 108313 | 640 | 1.98788e+07 | 170215 | 0.177558 | 4.07904 | 4(Loss) | true |
