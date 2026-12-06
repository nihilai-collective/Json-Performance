
----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 23557.9 | 0.0399832 | 460.836ms | 108313 | 80 | 245.886 | 4384.75 | 0.0592613 | 0.104499 | 1(Win) | true |
| simdjson (reflection) | 14305.6 | 0.0261768 | 729.548ms | 108313 | 80 | 285.807 | 7220.62 | 0.0522535 | 0.172405 | 2(Loss) | true |
| Glaze | 2695.2 | 0.113652 | 3880.34ms | 108313 | 640 | 1.21427e+06 | 38325.7 | 0.0586851 | 0.917984 | 3(Loss) | true |
