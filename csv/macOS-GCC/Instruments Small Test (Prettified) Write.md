
----
### Instruments Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15722.9 | 2.8335 | 52.0522ms | 9249 | 1280 | 323432 | 561 | 0.7431 | 1(Win) | true |
| Glaze | 2401.06 | 2.1831 | 440.808ms | 9249 | 40 | 257271 | 3673.6 | 1.05634 | 2(Loss) | true |
| simdjson (reflection) | 311.306 | 0.48671 | 3007.82ms | 9249 | 1280 | 2.43425e+07 | 28334 | 1.24927 | 3(Loss) | true |
