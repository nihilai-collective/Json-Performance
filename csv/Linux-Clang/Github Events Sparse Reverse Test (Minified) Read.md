
----
### Github Events Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5635.78 | 0.0282525 | 1634.01ms | 53331 | 4890 | 31788.7 | 9024.55 | 0.122775 | 0.908444 | 4.27927 | 0.713713 | 0.00171081 | 4.83533e-06 | 1.74087e-06 | 1(Win) | true |
| simdjson (ondemand) | 4102.62 | 0.0496708 | 1967.3ms | 53331 | 2560 | 97068.9 | 12397.1 | 0.0280955 | 1.24694 | 5.90276 | 0.947029 | 0.00233922 | 9.9101e-06 | 4.40937e-06 | 2(Loss) | true |
