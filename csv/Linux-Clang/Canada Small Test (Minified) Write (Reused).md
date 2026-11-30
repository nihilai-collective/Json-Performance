
----
### Canada Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1578.57 | 0.429192 | 1018.62ms | 4630 | 320 | 46119.8 | 2797.16 | 0.0808203 | 3.19202 | 10.5693 | 0.780562 | 0.000278078 | 1.34989e-05 | 0 | 1(Win) | true |
| Glaze | 981.821 | 0.0406646 | 1186.89ms | 4630 | 4890 | 16354.6 | 4497.27 | 0.0768252 | 5.15984 | 9.27779 | 0.568043 | 0.000259356 | 6.35139e-05 | 2.87977e-05 | 2(Loss) | true |
