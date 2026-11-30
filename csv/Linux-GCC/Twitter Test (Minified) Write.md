
----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13237.2 | 0.108145 | 3444.31ms | 475954 | 4890 | 6.72442e+06 | 34290 | 0.150663 | 0.186862 | 1(Win) | true |
| simdjson (reflection) | 9908.99 | 0.416267 | 4443.9ms | 475954 | 640 | 2.32699e+07 | 45807.4 | 0.228975 | 0.249687 | 2(Loss) | true |
| Glaze | 5668.92 | 0.425577 | 7874.77ms | 475954 | 40 | 4.64456e+06 | 80069.1 | 0.233614 | 0.436452 | 3(Loss) | true |
