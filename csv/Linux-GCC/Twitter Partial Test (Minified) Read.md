
----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 9257.14 | 0.187266 | 4876.89ms | 466906 | 640 | 5.19285e+06 | 48100.9 | 0.0489227 | 0.267263 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 9243.92 | 0.0656122 | 4847.16ms | 466906 | 4890 | 4.88455e+06 | 48169.6 | 0.155146 | 0.267631 | 1(Tie) | true |
| simdjson (reflection) | 7919.07 | 0.0990584 | 5756.18ms | 466906 | 1280 | 3.97103e+06 | 56228.4 | 0.187867 | 0.312415 | 3(Loss) | true |
| simdjson (ondemand) | 7602.23 | 0.772338 | 5806.39ms | 466906 | 30 | 6.13923e+06 | 58571.8 | 0.0210523 | 0.325492 | 4(Loss) | true |
| Glaze | 3028.45 | 0.320738 | 7600.47ms | 466906 | 40 | 8.89563e+06 | 147031 | 0.132139 | 0.817359 | 5(Loss) | true |
