
----
### Apache Builds Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1605.75 | 0.0974741 | 5602.42ms | 94653 | 1280 | 3.84328e+06 | 56215.6 | 0.119503 | 1.54108 | 1(Win) | true |
| Glaze | 1533.26 | 0.314538 | 6068.41ms | 94653 | 40 | 1.37164e+06 | 58873.2 | 0.449576 | 1.61402 | 2(Loss) | true |
| Jsonifier (two-stage) | 1410.19 | 0.182637 | 6599.45ms | 94653 | 160 | 2.18681e+06 | 64011.4 | 0.0570569 | 1.7549 | 3(Loss) | true |
| simdjson (reflection) | 1370.02 | 0.10582 | 6699.77ms | 94653 | 1280 | 6.22251e+06 | 65888.4 | 0.361913 | 1.80639 | 4(Loss) | true |
| simdjson (ondemand) | 1300.78 | 0.0877306 | 6990.38ms | 94653 | 2560 | 9.48867e+06 | 69395.5 | 0.0547621 | 1.90256 | 5(Loss) | true |
