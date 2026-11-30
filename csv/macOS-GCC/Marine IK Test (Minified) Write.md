
----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1813.86 | 0.214049 | 7114.69ms | 1922245 | 30 | 1.40398e+08 | 1.01066e+06 | 0.280374 | 1(Win) | true |
| simdjson (reflection) | 1307.67 | 0.306447 | 9187.56ms | 1922245 | 320 | 5.9058e+09 | 1.40187e+06 | 1.27334 | 2(Loss) | true |
| Glaze | 912.093 | 0.504242 | 6386.42ms | 1833577 | 30 | 2.80362e+09 | 1.91717e+06 | 0.328223 | 3(Loss) | true |
