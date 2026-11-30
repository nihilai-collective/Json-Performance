
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 831.468 | 0.129267 | 7409.25ms | 1834197 | 30 | 2.2187e+08 | 2.10378e+06 | 0.0739391 | 3.6551 | 1(Win) | true |
| Jsonifier (two-stage) | 699.499 | 0.0808368 | 8654.14ms | 1834197 | 40 | 1.63454e+08 | 2.50068e+06 | 0.32121 | 4.34471 | 2(Loss) | true |
| simdjson (ondemand) | 371.387 | 0.180107 | 7516.78ms | 1834197 | 80 | 5.75693e+09 | 4.70998e+06 | 0.222336 | 8.18368 | 3(Loss) | true |
| Glaze | 334.713 | 0.553377 | 8217.38ms | 1834197 | 30 | 2.50905e+10 | 5.22605e+06 | 0.197799 | 9.08042 | 4(Loss) | true |
