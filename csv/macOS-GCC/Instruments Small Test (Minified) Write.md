
----
### Instruments Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14892.9 | 2.19864 | 32.5688ms | 4669 | 4890 | 211302 | 298.981 | 0.49774 | 1(Win) | true |
| simdjson (reflection) | 9116.14 | 1.4978 | 52.8069ms | 4669 | 4890 | 261723 | 488.442 | 0.297669 | 2(Loss) | true |
| Glaze | 1994.46 | 0.288352 | 227.202ms | 4669 | 4890 | 202653 | 2232.54 | 0.119011 | 3(Loss) | true |
