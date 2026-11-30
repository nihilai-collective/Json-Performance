
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3283.09 | 0.116407 | 9512.32ms | 500299 | 30 | 858567 | 145327 | 0.0493355 | 1.53801 | 7.71274 | 1.39103 | 0.00654915 | 0.00271038 | 1.65901e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2269.04 | 0.0965043 | 6489.75ms | 500299 | 320 | 1.3177e+07 | 210275 | 0.116152 | 2.21787 | 10.9194 | 1.87293 | 0.0102493 | 0.0236314 | 3.06129e-05 | 2(Loss) | true |
| Glaze | 2158.27 | 0.0513074 | 6744.34ms | 500299 | 640 | 8.23357e+06 | 221067 | 0.177964 | 2.30697 | 10.4873 | 1.98596 | 0.00891888 | 0.00151959 | 2.03035e-05 | 3(Loss) | true |
| simdjson (reflection) | 1725.58 | 0.108453 | 8119.46ms | 500299 | 160 | 1.43879e+07 | 276500 | 0.0545007 | 2.90225 | 12.6336 | 2.11405 | 0.0107323 | 0.0179967 | 2.06377e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1721 | 0.0515917 | 8078.3ms | 500299 | 640 | 1.30929e+07 | 277235 | 0.098551 | 2.89023 | 13.0348 | 2.16497 | 0.00931978 | 0.0170327 | 2.91076e-05 | 5(Loss) | true |
