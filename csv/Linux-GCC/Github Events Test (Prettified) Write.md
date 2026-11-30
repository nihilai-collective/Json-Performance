
----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16978.1 | 0.0989959 | 456.945ms | 78778 | 80 | 1535.18 | 4425.04 | 0.155324 | 0.1449 | 1(Win) | true |
| Glaze | 5207.24 | 0.425071 | 1469.63ms | 78778 | 160 | 601780 | 14427.7 | 0.00164611 | 0.474526 | 2(Loss) | true |
| simdjson (reflection) | 659.043 | 0.243253 | 5891.84ms | 78778 | 160 | 1.23032e+07 | 113996 | 0.0239534 | 3.75511 | 3(Loss) | true |
