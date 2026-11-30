
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2387.48 | 0.242302 | 41.3811ms | 905 | 30 | 23.0172 | 361.5 | 0.268121 | 0.960331 | 1(Win) | true |
| Glaze | 2361.72 | 0.10998 | 40.9876ms | 905 | 160 | 25.8459 | 365.444 | 0.0770205 | 0.9727 | 2(Loss) | true |
| simdjson (reflection) | 1284.98 | 0.122259 | 73.0603ms | 905 | 30 | 20.2299 | 671.667 | 0.149105 | 1.85098 | 3(Loss) | true |
| simdjson (ondemand) | 477.371 | 0.0563811 | 184.765ms | 905 | 40 | 41.5635 | 1807.97 | 0.0216586 | 5.10793 | 4(Loss) | true |
