
----
### Instruments Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 610.429 | 0.0368405 | 1457.89ms | 4669 | 2560 | 18487.2 | 7294.39 | 0.179892 | 8.34331 | 36.4736 | 7.24139 | 0.00974697 | 3.48877e-05 | 4.68516e-06 | 1(Win) | true |
| simdjson (ondemand) | 249.44 | 0.039289 | 2514.4ms | 4669 | 2560 | 125921 | 17850.8 | 0.0697136 | 20.4495 | 103.742 | 18.7126 | 0.0344302 | 4.05768e-05 | 4.18318e-06 | 2(Loss) | true |
