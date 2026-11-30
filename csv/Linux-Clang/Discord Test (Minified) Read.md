
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 11505.2 | 0.0437483 | 1187.63ms | 56369 | 4890 | 20432.5 | 4672.46 | 0.0693423 | 0.448656 | 2.37219 | 0.170856 | 3.60283e-05 | 3.27959e-06 | 1.09924e-06 | 1(Win) | true |
| simdjson (stage-1) | 10348.5 | 0.0361325 | 1235.16ms | 56369 | 40 | 140.922 | 5194.73 | 0.00529355 | 0.501684 | 2.3721 | 0.103674 | 9.66843e-05 | 2.21753e-06 | 4.43506e-07 | 2(Loss) | true |
