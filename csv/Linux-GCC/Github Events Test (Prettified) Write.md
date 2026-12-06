
----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17966.2 | 0.11148 | 417.257ms | 78778 | 30 | 651.954 | 4181.67 | 0.00797067 | 0.136878 | 1(Win) | true |
| Glaze | 5434.46 | 0.154163 | 1402.46ms | 78778 | 2560 | 1.16279e+06 | 13824.5 | 0.0932952 | 0.454715 | 2(Loss) | true |
| simdjson (reflection) | 679.352 | 0.172366 | 5680.29ms | 78778 | 160 | 5.81361e+06 | 110589 | 0.152361 | 3.643 | 3(Loss) | true |
