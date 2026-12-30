#include <boost/test/unit_test.hpp>
#include <test/qtumtests/test_utils.h>
#include <qtum/qtumutils.h>
#include <chainparams.h>

namespace AmsterdamTest{

const dev::u256 GASLIMIT = dev::u256(6000000);
const dev::Address SENDERADDRESS = dev::Address("0101010101010101010101010101010101010101");
const dev::h256 HASHTX = dev::h256(ParseHex("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"));
const dev::h256 CONTRACT_CREATED_EVENT = dev::h256(ParseHex("d641201e1308e7b4cb8b04b78fc67dc6de9e05f8079b303185e5966247bf14c4"));
const dev::h256 TRANSFER_EVENT = dev::h256(ParseHex("ddf252ad1be2c89b69c2b068fc378daa952ba7f163c4a11628f55a4df523b3ef"));

std::vector<unsigned char> concat(
    const std::vector<unsigned char>& a,
    const std::vector<unsigned char>& b)
{
    std::vector<unsigned char> result;
    result.reserve(a.size() + b.size());
    result.insert(result.end(), a.begin(), a.end());
    result.insert(result.end(), b.begin(), b.end());
    return result;
}

// Codes used to check that amsterdam fork
const std::vector<valtype> CODE = {
    // EIP-7708
    /*
    // SPDX-License-Identifier: MIT
    pragma solidity ^0.8.20;

    contract TempContract {
        constructor() payable {}

        receive() external payable {}

        function destroy(address payable beneficiary) external {
            selfdestruct(beneficiary);
        }
    }

    contract Factory {
        event ContractCreated(
            address indexed tempContract,
            bool indexed fundedInConstructor,
            uint256 amount
        );

        /// Create empty contract -> fund it -> destroy it
        function depositCreateEmptyThenFund() external payable {
            require(msg.value > 0, "No ETH sent");

            TempContract temp = new TempContract();

            emit ContractCreated(
                address(temp),
                false,
                msg.value
            );

            (bool success, ) = address(temp).call{value: msg.value}("");
            require(success, "Funding failed");

            temp.destroy(payable(msg.sender));
        }

        /// Create funded contract -> destroy it
        function depositCreateFunded() external payable {
            require(msg.value > 0, "No ETH sent");

            TempContract temp = new TempContract{value: msg.value}();

            emit ContractCreated(
                address(temp),
                true,
                msg.value
            );

            temp.destroy(payable(msg.sender));
        }
    }
    */
    valtype(ParseHex("6080604052348015600e575f5ffd5b506106498061001c5f395ff3fe608060405260043610610028575f3560e01c8063cd63d3b21461002c578063e2f110fa14610036575b5f5ffd5b610034610040565b005b61003e610168565b005b5f3411610082576040517f08c379a00000000000000000000000000000000000000000000000000000000081526004016100799061039c565b60405180910390fd5b5f3460405161009090610335565b6040518091039082f09050801580156100ab573d5f5f3e3d5ffd5b509050600115158173ffffffffffffffffffffffffffffffffffffffff167fd641201e1308e7b4cb8b04b78fc67dc6de9e05f8079b303185e5966247bf14c4346040516100f891906103d2565b60405180910390a38073ffffffffffffffffffffffffffffffffffffffff1662f55d9d336040518263ffffffff1660e01b8152600401610138919061042a565b5f604051808303815f87803b15801561014f575f5ffd5b505af1158015610161573d5f5f3e3d5ffd5b5050505050565b5f34116101aa576040517f08c379a00000000000000000000000000000000000000000000000000000000081526004016101a19061039c565b60405180910390fd5b5f6040516101b790610335565b604051809103905ff0801580156101d0573d5f5f3e3d5ffd5b5090505f15158173ffffffffffffffffffffffffffffffffffffffff167fd641201e1308e7b4cb8b04b78fc67dc6de9e05f8079b303185e5966247bf14c43460405161021c91906103d2565b60405180910390a35f8173ffffffffffffffffffffffffffffffffffffffff163460405161024990610470565b5f6040518083038185875af1925050503d805f8114610283576040519150601f19603f3d011682016040523d82523d5f602084013e610288565b606091505b50509050806102cc576040517f08c379a00000000000000000000000000000000000000000000000000000000081526004016102c3906104ce565b60405180910390fd5b8173ffffffffffffffffffffffffffffffffffffffff1662f55d9d336040518263ffffffff1660e01b8152600401610304919061042a565b5f604051808303815f87803b15801561031b575f5ffd5b505af115801561032d573d5f5f3e3d5ffd5b505050505050565b610127806104ed83390190565b5f82825260208201905092915050565b7f4e6f204554482073656e740000000000000000000000000000000000000000005f82015250565b5f610386600b83610342565b915061039182610352565b602082019050919050565b5f6020820190508181035f8301526103b38161037a565b9050919050565b5f819050919050565b6103cc816103ba565b82525050565b5f6020820190506103e55f8301846103c3565b92915050565b5f73ffffffffffffffffffffffffffffffffffffffff82169050919050565b5f610414826103eb565b9050919050565b6104248161040a565b82525050565b5f60208201905061043d5f83018461041b565b92915050565b5f81905092915050565b50565b5f61045b5f83610443565b91506104668261044d565b5f82019050919050565b5f61047a82610450565b9150819050919050565b7f46756e64696e67206661696c65640000000000000000000000000000000000005f82015250565b5f6104b8600e83610342565b91506104c382610484565b602082019050919050565b5f6020820190508181035f8301526104e5816104ac565b905091905056fe6080604052610116806100115f395ff3fe608060405260043610601d575f3560e01c8062f55d9d146027576023565b36602357005b5f5ffd5b3480156031575f5ffd5b50604860048036038101906044919060ba565b604a565b005b8073ffffffffffffffffffffffffffffffffffffffff16ff5b5f5ffd5b5f73ffffffffffffffffffffffffffffffffffffffff82169050919050565b5f608e826067565b9050919050565b609c816086565b811460a5575f5ffd5b50565b5f8135905060b4816095565b92915050565b5f6020828403121560cc5760cb6063565b5b5f60d78482850160a8565b9150509291505056fea2646970667358221220f28769d8f58aa866ea552a92cc02b4c01341b9c024d8a26e0034c0781063376f64736f6c63430008220033a264697066735822122060ce9800649945164a0739a2d42dd58c5a40e061dcd4ce915eddbe47c86d4c6d64736f6c63430008220033")),
    // depositCreateEmptyThenFund()
    valtype(ParseHex("e2f110fa")),
    // depositCreateFunded()
    valtype(ParseHex("cd63d3b2")),
    // EIP-8037
    /*
    // SPDX-License-Identifier: MIT
    pragma solidity ^0.8.20;

    contract StateGasConsumer {
        uint256 private nextSlot;
        uint256 private nextSalt;

        mapping(uint256 => uint256) private data;

        // --------------------------------------------------
        // Storage tests
        // --------------------------------------------------

        // Creates one new storage slot.
        // State gas: 97,920 (195,840 if the slot is initially zero)
        function createStorageEntry() external {
            data[nextSlot++] = 1;
        }

        // Creates two new storage slots.
        // State gas: 195,840
        function createTwoStorageEntries() external {
            data[nextSlot++] = 1;
            data[nextSlot++] = 1;
        }

        // Creates a slot and clears it in the same transaction.
        // Net state gas: 0
        function createAndClearStorageEntry() external {
            uint256 slot = nextSlot++;
            data[slot] = 1;
            delete data[slot];
        }

        // Creates a new storage slot and reverts.
        // Net state gas: 0
        function createStorageEntryAndRevert() external {
            data[nextSlot++] = 1;
            revert("Storage reverted");
        }

        // Creates a storage slot and catches the internal revert.
        // Net state gas: 0
        function createStorageEntryAndCatchRevert() external {
            try this.createStorageEntryAndRevert() {
                // Unreachable.
            } catch {
                // The internal call reverted.
            }
        }

        // Creates storage entries across nested calls.
        // The deepest call reverts, and each parent propagates the revert.
        // Expected net state gas: 0.
        function createStorageEntryAndNestedRevert() external {
            try this.nestedStorageRevert(3) {
                // Unreachable.
            } catch {
                // All nested state changes were reverted.
            }
        }

        // Creates a storage entry and recursively calls itself.
        // Reverts at the deepest level.
        function nestedStorageRevert(uint256 depth) external {
            data[nextSlot++] = 1;

            if (depth == 0) {
                revert("Nested storage revert");
            }

            this.nestedStorageRevert(depth - 1);
        }

        // Updates an existing nonzero slot.
        // State gas: 0 (97,920 if the slot is initially zero)
        function updateStorageEntry() external {
            data[0] = data[0] + 1;
        }

        // Clears an existing slot.
        // State gas: 0
        function clearStorageEntry() external {
            delete data[0];
        }

        // --------------------------------------------------
        // Contract deployment
        // --------------------------------------------------

        // Creates a new contract using CREATE.
        // State gas: 183,600 + 1,530 * deployed bytecode size.
        function deployContract() external {
            new StateGasChild();
        }

        // Creates a new contract using CREATE2.
        // State gas: 281,520 + 1,530 * deployed bytecode size.
        function deployContractCreate2() external {
            new StateGasChild{
                salt: bytes32(nextSalt++)
            }();
        }

        // Deploys a new contract and transfers ETH to it.
        // State gas: 183,600 + 1,530 * deployed bytecode size.
        function deployContractAndSend() external payable {
            StateGasChild child = new StateGasChild();

            (bool success, ) = payable(address(child)).call{value: msg.value}("");
            require(success, "ETH transfer failed");
        }

        // Deploys a new contract and reverts.
        // Net state gas: 0
        function deployContractAndRevert() external {
            new StateGasChild();
            revert("Deployment reverted");
        }

        // --------------------------------------------------
        // SELFDESTRUCT
        // --------------------------------------------------

        // Creates and destroys a contract in one transaction.
        // State gas: 183,600 + 1,530 * deployed bytecode size.
        // SELFDESTRUCT does not refund state gas.
        function createAndDestroyContract() external {
            StateGasChild child = new StateGasChild();
            child.destroy();
        }
    }

    contract StateGasChild {
        constructor() payable {}

        // Accepts ETH transferred after deployment.
        receive() external payable {}

        function destroy() external {
            selfdestruct(payable(msg.sender));
        }
    }
    */
    valtype(ParseHex("6080604052348015600e575f5ffd5b50610bec8061001c5f395ff3fe6080604052600436106100db575f3560e01c8063764745591161007e578063e7127ba111610058578063e7127ba1146101c1578063f6ba8af7146101d7578063f6f04b81146101ed578063f7643c2c14610203576100db565b8063764745591461016d5780638a3a598914610195578063d0ce6b7e146101ab576100db565b806333aebc0b116100ba57806333aebc0b14610121578063513c7ae81461013757806351ac7fbc146101415780636cd5c39b14610157576100db565b806217b859146100df57806309d8a338146100f557806312d94ef11461010b575b5f5ffd5b3480156100ea575f5ffd5b506100f3610219565b005b348015610100575f5ffd5b5061010961022f565b005b348015610116575f5ffd5b5061011f610275565b005b34801561012c575f5ffd5b506101356102aa565b005b61013f61030c565b005b34801561014c575f5ffd5b506101556103e1565b005b348015610162575f5ffd5b5061016b610468565b005b348015610178575f5ffd5b50610193600480360381019061018e91906107a4565b610491565b005b3480156101a0575f5ffd5b506101a9610573565b005b3480156101b6575f5ffd5b506101bf6105b8565b005b3480156101cc575f5ffd5b506101d5610611565b005b3480156101e2575f5ffd5b506101eb61063e565b005b3480156101f8575f5ffd5b506102016106a3565b005b34801561020e575f5ffd5b506102176106fb565b005b60025f5f81526020019081526020015f205f9055565b5f5f5f815480929190610241906107fc565b919050559050600160025f8381526020019081526020015f208190555060025f8281526020019081526020015f205f905550565b600160025f5f81526020019081526020015f20546102939190610843565b60025f5f81526020019081526020015f2081905550565b6040516102b690610761565b604051809103905ff0801580156102cf573d5f5f3e3d5ffd5b50506040517f08c379a0000000000000000000000000000000000000000000000000000000008152600401610303906108d0565b60405180910390fd5b5f60405161031990610761565b604051809103905ff080158015610332573d5f5f3e3d5ffd5b5090505f8173ffffffffffffffffffffffffffffffffffffffff163460405161035a9061091b565b5f6040518083038185875af1925050503d805f8114610394576040519150601f19603f3d011682016040523d82523d5f602084013e610399565b606091505b50509050806103dd576040517f08c379a00000000000000000000000000000000000000000000000000000000081526004016103d490610979565b60405180910390fd5b5050565b5f6040516103ee90610761565b604051809103905ff080158015610407573d5f5f3e3d5ffd5b5090508073ffffffffffffffffffffffffffffffffffffffff166383197ef06040518163ffffffff1660e01b81526004015f604051808303815f87803b15801561044f575f5ffd5b505af1158015610461573d5f5f3e3d5ffd5b5050505050565b60405161047490610761565b604051809103905ff08015801561048d573d5f5f3e3d5ffd5b5050565b600160025f5f5f8154809291906104a7906107fc565b9190505581526020019081526020015f20819055505f81036104fe576040517f08c379a00000000000000000000000000000000000000000000000000000000081526004016104f5906109e1565b60405180910390fd5b3073ffffffffffffffffffffffffffffffffffffffff16637647455960018361052791906109ff565b6040518263ffffffff1660e01b81526004016105439190610a41565b5f604051808303815f87803b15801561055a575f5ffd5b505af115801561056c573d5f5f3e3d5ffd5b5050505050565b60015f815480929190610585906107fc565b919050555f1b60405161059790610761565b8190604051809103905ff59050801580156105b4573d5f5f3e3d5ffd5b5050565b3073ffffffffffffffffffffffffffffffffffffffff1663f7643c2c6040518163ffffffff1660e01b81526004015f604051808303815f87803b1580156105fd575f5ffd5b505af192505050801561060e575060015b50565b600160025f5f5f815480929190610627906107fc565b9190505581526020019081526020015f2081905550565b3073ffffffffffffffffffffffffffffffffffffffff16637647455960036040518263ffffffff1660e01b81526004016106789190610a9c565b5f604051808303815f87803b15801561068f575f5ffd5b505af19250505080156106a0575060015b50565b600160025f5f5f8154809291906106b9906107fc565b9190505581526020019081526020015f2081905550600160025f5f5f8154809291906106e4906107fc565b9190505581526020019081526020015f2081905550565b600160025f5f5f815480929190610711906107fc565b9190505581526020019081526020015f20819055506040517f08c379a000000000000000000000000000000000000000000000000000000000815260040161075890610aff565b60405180910390fd5b609980610b1e83390190565b5f5ffd5b5f819050919050565b61078381610771565b811461078d575f5ffd5b50565b5f8135905061079e8161077a565b92915050565b5f602082840312156107b9576107b861076d565b5b5f6107c684828501610790565b91505092915050565b7f4e487b71000000000000000000000000000000000000000000000000000000005f52601160045260245ffd5b5f61080682610771565b91507fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff8203610838576108376107cf565b5b600182019050919050565b5f61084d82610771565b915061085883610771565b92508282019050808211156108705761086f6107cf565b5b92915050565b5f82825260208201905092915050565b7f4465706c6f796d656e74207265766572746564000000000000000000000000005f82015250565b5f6108ba601383610876565b91506108c582610886565b602082019050919050565b5f6020820190508181035f8301526108e7816108ae565b9050919050565b5f81905092915050565b50565b5f6109065f836108ee565b9150610911826108f8565b5f82019050919050565b5f610925826108fb565b9150819050919050565b7f455448207472616e73666572206661696c6564000000000000000000000000005f82015250565b5f610963601383610876565b915061096e8261092f565b602082019050919050565b5f6020820190508181035f83015261099081610957565b9050919050565b7f4e65737465642073746f726167652072657665727400000000000000000000005f82015250565b5f6109cb601583610876565b91506109d682610997565b602082019050919050565b5f6020820190508181035f8301526109f8816109bf565b9050919050565b5f610a0982610771565b9150610a1483610771565b9250828203905081811115610a2c57610a2b6107cf565b5b92915050565b610a3b81610771565b82525050565b5f602082019050610a545f830184610a32565b92915050565b5f819050919050565b5f819050919050565b5f610a86610a81610a7c84610a5a565b610a63565b610771565b9050919050565b610a9681610a6c565b82525050565b5f602082019050610aaf5f830184610a8d565b92915050565b7f53746f72616765207265766572746564000000000000000000000000000000005f82015250565b5f610ae9601083610876565b9150610af482610ab5565b602082019050919050565b5f6020820190508181035f830152610b1681610add565b905091905056fe6080604052608a80600f5f395ff3fe608060405260043610601e575f3560e01c806383197ef0146028576024565b36602457005b5f5ffd5b3480156032575f5ffd5b506039603b565b005b3373ffffffffffffffffffffffffffffffffffffffff16fffea2646970667358221220808bf82ca951992b44cf803401678ff9e5f5dfb21e4bd5834933f2840c96d91864736f6c63430008220033a26469706673582212203878db71b382d8e2578fa075b67464f7cd0de50b5b7ed35ecf299f802f6af34c64736f6c63430008220033")),
    // createStorageEntry()
    valtype(ParseHex("e7127ba1")),
    // createTwoStorageEntries()
    valtype(ParseHex("f6f04b81")),
    // createAndClearStorageEntry()
    valtype(ParseHex("09d8a338")),
    // updateStorageEntry()
    valtype(ParseHex("12d94ef1")),
    // clearStorageEntry()
    valtype(ParseHex("0017b859")),
    // deployContract()
    valtype(ParseHex("6cd5c39b")),
    // deployContractCreate2()
    valtype(ParseHex("8a3a5989")),
    // createAndDestroyContract()
    valtype(ParseHex("51ac7fbc")),
    // deployContractAndSend()
    valtype(ParseHex("513c7ae8")),
    // createStorageEntryAndRevert()
    valtype(ParseHex("f7643c2c")),
    // createStorageEntryAndCatchRevert()
    valtype(ParseHex("d0ce6b7e")),
    // deployContractAndRevert()
    valtype(ParseHex("33aebc0b")),
    // createStorageEntryAndNestedRevert()
    valtype(ParseHex("f6ba8af7")),
    // nestedStorageRevert(3)
    valtype(ParseHex("764745590000000000000000000000000000000000000000000000000000000000000003")),
};

// Codes IDs used to check that amsterdam fork is present
enum class CodeID
{
    transferLogContract = 0,
    logDepositCreateEmptyThenFund,
    logDepositCreateFunded,
    stateGasConsumerContract,
    consumerCreateStorageEntry,
    consumerCreateTwoStorageEntries,
    consumerCreateAndClearStorageEntry,
    consumerUpdateStorageEntry,
    consumerClearStorageEntry,
    consumerDeployContract,
    consumerDeployContractCreate2,
    consumerCreateAndDestroyContract,
    consumerDeployContractAndSend,
    consumerCreateStorageEntryAndRevert,
    consumerCreateStorageEntryAndCatchRevert,
    consumerDeployContractAndRevert,
    consumerCreateStorageEntryAndNestedRevert,
    consumerNestedStorageRevert
};

// Get the code identified by the ID
valtype getCode(CodeID id)
{
    return CODE[(int)id];
}

// Get the code identified by the ID
valtype getCode(CodeID id, dev::h256 nWord)
{
    valtype vCode = getCode(id);
    valtype vWord = nWord.asBytes();
    return concat(vCode, vWord);
}

void genesisLoading(){
    const CChainParams& chainparams = Params();
    int coinbaseMaturity = Params().GetConsensus().CoinbaseMaturity(0);
    int forkHeight = coinbaseMaturity + 499;
    dev::eth::EVMConsensus evmConsensus;
    evmConsensus.QIP6Height = coinbaseMaturity;
    evmConsensus.QIP7Height = coinbaseMaturity;
    evmConsensus.nMuirGlacierHeight = coinbaseMaturity;
    evmConsensus.nLondonHeight = coinbaseMaturity;
    evmConsensus.nShanghaiHeight = coinbaseMaturity;
    evmConsensus.nCancunHeight = coinbaseMaturity;
    evmConsensus.nPectraHeight = coinbaseMaturity;
    evmConsensus.nOsakaHeight = coinbaseMaturity;
    evmConsensus.nAmsterdamHeight = forkHeight;
    UpdateAmsterdamHeight(forkHeight);
    dev::eth::ChainParams cp(chainparams.EVMGenesisInfo(evmConsensus));
    globalState->populateFrom(cp.genesisState);
    globalSealEngine = std::unique_ptr<dev::eth::SealEngineFace>(cp.createSealEngine());
    globalState->db().commit();
}

void createNewBlocks(TestChain100Setup* testChain100Setup, size_t n){
    std::function<void(size_t n)> generateBlocks = [&](size_t n){
        dev::h256 oldHashStateRoot = globalState->rootHash();
        dev::h256 oldHashUTXORoot = globalState->rootHashUTXO();
        for(size_t i = 0; i < n; i++){
            testChain100Setup->CreateAndProcessBlock({}, GetScriptForRawPubKey(testChain100Setup->coinbaseKey.GetPubKey()));
        }
        globalState->setRoot(oldHashStateRoot);
        globalState->setRootUTXO(oldHashUTXORoot);
    };

    generateBlocks(n);
}
BOOST_FIXTURE_TEST_SUITE(amsterdamfork_tests, TestChain100Setup)
BOOST_AUTO_TEST_CASE(max_code_size_after_fork){
    genesisLoading();
    createNewBlocks(this, 499);
    BOOST_CHECK_EQUAL(globalSealEngine->getQtumSchedule().maxCodeSize, 0x10000);
}

BOOST_AUTO_TEST_CASE(max_code_size_before_fork){
    genesisLoading();
    createNewBlocks(this, 498);
    BOOST_CHECK_EQUAL(globalSealEngine->getQtumSchedule().maxCodeSize, 0x6000);
}

BOOST_AUTO_TEST_CASE(transfer_log_after_fork){
    genesisLoading();
    createNewBlocks(this, 499);
    dev::h256 hashTx(HASHTX);

    // Create contract
    std::vector<QtumTransaction> txs;
    txs.push_back(createQtumTransaction(getCode(CodeID::transferLogContract), 0, GASLIMIT, dev::u256(1), ++hashTx, dev::Address()));
    auto result = executeBC(txs, *m_node.chainman);
    BOOST_CHECK_EQUAL(result.first[0].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[0].execRes.gasUsed, 2510980);
    BOOST_CHECK_EQUAL(result.first[0].execRes.output.size(), 1609);

    // Create transfer log transactions
    dev::Address proxy = createQtumAddress(txs[0].getHashWith(), txs[0].getNVout());
    std::vector<QtumTransaction> txAmsterdam;
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::logDepositCreateEmptyThenFund), COIN, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::logDepositCreateFunded), COIN, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    result = executeBC(txAmsterdam, *m_node.chainman);

    // Check deposit, create empty contract, then fund
    BOOST_CHECK_EQUAL(result.first[0].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[0].execRes.gasUsed, 662929);
    BOOST_CHECK_EQUAL(result.first[0].execRes.output.size(), 0);
    BOOST_CHECK_EQUAL(result.first[0].txRec.log().size(), 4);

    // Check the deposit function transfer log
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[0].address, dev::SystemAddress);
    BOOST_CHECK_EQUAL(dev::h256(result.first[0].txRec.log()[0].data), dev::h256(COIN));
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[0].topics.size(), 3);
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[0].topics[0], TRANSFER_EVENT);
    BOOST_CHECK_EQUAL(dev::right160(result.first[0].txRec.log()[0].topics[1]), SENDERADDRESS);
    BOOST_CHECK_EQUAL(dev::right160(result.first[0].txRec.log()[0].topics[2]), proxy);

    // Check the contract created event log
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[1].address, proxy);
    BOOST_CHECK_EQUAL(dev::h256(result.first[0].txRec.log()[1].data), dev::h256(COIN));
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[1].topics.size(), 3);
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[1].topics[0], CONTRACT_CREATED_EVENT);
    dev::Address contractAddress = dev::right160(result.first[0].txRec.log()[1].topics[1]);
    BOOST_CHECK(contractAddress != dev::ZeroAddress);
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[1].topics[2], dev::h256(0));

    // Check the create contract transfer log
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[2].address, dev::SystemAddress);
    BOOST_CHECK_EQUAL(dev::h256(result.first[0].txRec.log()[2].data), dev::h256(COIN));
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[2].topics.size(), 3);
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[2].topics[0], TRANSFER_EVENT);
    BOOST_CHECK_EQUAL(dev::right160(result.first[0].txRec.log()[2].topics[1]), proxy);
    BOOST_CHECK_EQUAL(dev::right160(result.first[0].txRec.log()[2].topics[2]), contractAddress);

    // Check the self-destruct contract transfer log
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[3].address, dev::SystemAddress);
    BOOST_CHECK_EQUAL(dev::h256(result.first[0].txRec.log()[3].data), dev::h256(COIN));
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[3].topics.size(), 3);
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[3].topics[0], TRANSFER_EVENT);
    BOOST_CHECK_EQUAL(dev::right160(result.first[0].txRec.log()[3].topics[1]), contractAddress);
    BOOST_CHECK_EQUAL(dev::right160(result.first[0].txRec.log()[3].topics[2]), SENDERADDRESS);

    // Check deposit, create funded
    BOOST_CHECK_EQUAL(result.first[1].execRes.excepted, dev::eth::TransactionException::CreateWithValue);
    BOOST_CHECK_EQUAL(result.first[1].execRes.gasUsed, GASLIMIT);
    BOOST_CHECK_EQUAL(result.first[1].execRes.output.size(), 0);
}

BOOST_AUTO_TEST_CASE(transfer_log_before_fork){
    genesisLoading();
    createNewBlocks(this, 498);
    dev::h256 hashTx(HASHTX);

    // Create contract
    std::vector<QtumTransaction> txs;
    txs.push_back(createQtumTransaction(getCode(CodeID::transferLogContract), 0, GASLIMIT, dev::u256(1), ++hashTx, dev::Address()));
    auto result = executeBC(txs, *m_node.chainman);
    BOOST_CHECK_EQUAL(result.first[0].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[0].execRes.gasUsed, 399600);
    BOOST_CHECK_EQUAL(result.first[0].execRes.output.size(), 1609);

    // Create transfer log transactions
    dev::Address proxy = createQtumAddress(txs[0].getHashWith(), txs[0].getNVout());
    std::vector<QtumTransaction> txAmsterdam;
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::logDepositCreateEmptyThenFund), COIN, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::logDepositCreateFunded), COIN, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    result = executeBC(txAmsterdam, *m_node.chainman);

    // Check deposit, create empty contract, then fund
    BOOST_CHECK_EQUAL(result.first[0].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[0].execRes.gasUsed, 126735);
    BOOST_CHECK_EQUAL(result.first[0].execRes.output.size(), 0);
    BOOST_CHECK_EQUAL(result.first[0].txRec.log().size(), 1);

    // Check the contract created event log
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[0].address, proxy);
    BOOST_CHECK_EQUAL(dev::h256(result.first[0].txRec.log()[0].data), dev::h256(COIN));
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[0].topics.size(), 3);
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[0].topics[0], CONTRACT_CREATED_EVENT);
    BOOST_CHECK(dev::right160(result.first[0].txRec.log()[0].topics[1]) != dev::ZeroAddress);
    BOOST_CHECK_EQUAL(result.first[0].txRec.log()[0].topics[2], dev::h256(0));

    // Check deposit, create funded
    BOOST_CHECK_EQUAL(result.first[1].execRes.excepted, dev::eth::TransactionException::CreateWithValue);
    BOOST_CHECK_EQUAL(result.first[1].execRes.gasUsed, GASLIMIT);
    BOOST_CHECK_EQUAL(result.first[1].execRes.output.size(), 0);
}

BOOST_AUTO_TEST_CASE(state_gas_after_fork){
    genesisLoading();
    createNewBlocks(this, 499);
    dev::h256 hashTx(HASHTX);

    // Create contract
    std::vector<QtumTransaction> txs;
    txs.push_back(createQtumTransaction(getCode(CodeID::stateGasConsumerContract), 0, GASLIMIT, dev::u256(1), ++hashTx, dev::Address()));
    auto result = executeBC(txs, *m_node.chainman);
    BOOST_CHECK_EQUAL(result.first[0].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[0].execRes.gasUsed, 4741541);
    BOOST_CHECK_EQUAL(result.first[0].execRes.stateGasUsed, 4669560);
    BOOST_CHECK_EQUAL(result.first[0].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[0].execRes.output.size(), 3052);

    // Create state gas transactions
    dev::Address proxy = createQtumAddress(txs[0].getHashWith(), txs[0].getNVout());
    std::vector<QtumTransaction> txAmsterdam;
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerCreateStorageEntry), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerCreateTwoStorageEntries), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerCreateAndClearStorageEntry), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerUpdateStorageEntry), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerClearStorageEntry), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerDeployContract), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerDeployContractCreate2), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerCreateAndDestroyContract), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerDeployContractAndSend), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerCreateStorageEntryAndRevert), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerCreateStorageEntryAndCatchRevert), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerDeployContractAndRevert), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerCreateStorageEntryAndNestedRevert), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerNestedStorageRevert), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    result = executeBC(txAmsterdam, *m_node.chainman);

    // Check create storage entry
    BOOST_CHECK_EQUAL(result.first[0].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[0].execRes.gasUsed, 235607);
    BOOST_CHECK_EQUAL(result.first[0].execRes.stateGasUsed, 195840);
    BOOST_CHECK_EQUAL(result.first[0].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[0].execRes.output.size(), 0);

    // Check create two storage entries
    BOOST_CHECK_EQUAL(result.first[1].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[1].execRes.gasUsed, 248189);
    BOOST_CHECK_EQUAL(result.first[1].execRes.stateGasUsed, 195840);
    BOOST_CHECK_EQUAL(result.first[1].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[1].execRes.output.size(), 0);

    // Check create and clear storage entry
    BOOST_CHECK_EQUAL(result.first[2].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[2].execRes.gasUsed, 20787);
    BOOST_CHECK_EQUAL(result.first[2].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[2].execRes.gasRefunded, 19200);
    BOOST_CHECK_EQUAL(result.first[2].execRes.output.size(), 0);

    // Check update storage entry
    BOOST_CHECK_EQUAL(result.first[3].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[3].execRes.gasUsed, 27824);
    BOOST_CHECK_EQUAL(result.first[3].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[3].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[3].execRes.output.size(), 0);

    // Check clear storage entry
    BOOST_CHECK_EQUAL(result.first[4].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[4].execRes.gasUsed, 22602);
    BOOST_CHECK_EQUAL(result.first[4].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[4].execRes.gasRefunded, 4800);
    BOOST_CHECK_EQUAL(result.first[4].execRes.output.size(), 0);

    // Check deploy contract
    BOOST_CHECK_EQUAL(result.first[5].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[5].execRes.gasUsed, 422268);
    BOOST_CHECK_EQUAL(result.first[5].execRes.stateGasUsed, 394740);
    BOOST_CHECK_EQUAL(result.first[5].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[5].execRes.output.size(), 0);

    // Check deploy contract create2
    BOOST_CHECK_EQUAL(result.first[6].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[6].execRes.gasUsed, 532542);
    BOOST_CHECK_EQUAL(result.first[6].execRes.stateGasUsed, 492660);
    BOOST_CHECK_EQUAL(result.first[6].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[6].execRes.output.size(), 0);

    // Check create and destroy contract
    BOOST_CHECK_EQUAL(result.first[7].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[7].execRes.gasUsed, 430804);
    BOOST_CHECK_EQUAL(result.first[7].execRes.stateGasUsed, 394740);
    BOOST_CHECK_EQUAL(result.first[7].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[7].execRes.output.size(), 0);

    // Check deploy contract and send
    BOOST_CHECK_EQUAL(result.first[8].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[8].execRes.gasUsed, 422665);
    BOOST_CHECK_EQUAL(result.first[8].execRes.stateGasUsed, 394740);
    BOOST_CHECK_EQUAL(result.first[8].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[8].execRes.output.size(), 0);

    // Check create storage entry and revert
    BOOST_CHECK_EQUAL(result.first[9].execRes.excepted, dev::eth::TransactionException::RevertInstruction);
    BOOST_CHECK_EQUAL(result.first[9].execRes.gasUsed, 40118);
    BOOST_CHECK_EQUAL(result.first[9].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[9].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[9].execRes.output.size(), 100);

    // Check create storage entry and catch revert
    BOOST_CHECK_EQUAL(result.first[10].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[10].execRes.gasUsed, 43664);
    BOOST_CHECK_EQUAL(result.first[10].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[10].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[10].execRes.output.size(), 0);

    // Check deploy contract and revert
    BOOST_CHECK_EQUAL(result.first[11].execRes.excepted, dev::eth::TransactionException::RevertInstruction);
    BOOST_CHECK_EQUAL(result.first[11].execRes.gasUsed, 27732);
    BOOST_CHECK_EQUAL(result.first[11].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[11].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[11].execRes.output.size(), 100);

    // Check create storage entry and nested revert
    BOOST_CHECK_EQUAL(result.first[12].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[12].execRes.gasUsed, 91417);
    BOOST_CHECK_EQUAL(result.first[12].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[12].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[12].execRes.output.size(), 0);

    // Check nested storage revert
    BOOST_CHECK_EQUAL(result.first[13].execRes.excepted, dev::eth::TransactionException::RevertInstruction);
    BOOST_CHECK_EQUAL(result.first[13].execRes.gasUsed, 87756);
    BOOST_CHECK_EQUAL(result.first[13].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[13].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[13].execRes.output.size(), 100);
}

BOOST_AUTO_TEST_CASE(state_gas_before_fork){
    genesisLoading();
    createNewBlocks(this, 498);
    dev::h256 hashTx(HASHTX);

    // Create contract
    std::vector<QtumTransaction> txs;
    txs.push_back(createQtumTransaction(getCode(CodeID::stateGasConsumerContract), 0, GASLIMIT, dev::u256(1), ++hashTx, dev::Address()));
    auto result = executeBC(txs, *m_node.chainman);
    BOOST_CHECK_EQUAL(result.first[0].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[0].execRes.gasUsed, 710611);
    BOOST_CHECK_EQUAL(result.first[0].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[0].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[0].execRes.output.size(), 3052);

    // Create state gas transactions
    dev::Address proxy = createQtumAddress(txs[0].getHashWith(), txs[0].getNVout());
    std::vector<QtumTransaction> txAmsterdam;
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerCreateStorageEntry), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerCreateTwoStorageEntries), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerCreateAndClearStorageEntry), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerUpdateStorageEntry), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerClearStorageEntry), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerDeployContract), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerDeployContractCreate2), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerCreateAndDestroyContract), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerDeployContractAndSend), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerCreateStorageEntryAndRevert), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerCreateStorageEntryAndCatchRevert), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerDeployContractAndRevert), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerCreateStorageEntryAndNestedRevert), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    txAmsterdam.push_back(createQtumTransaction(getCode(CodeID::consumerNestedStorageRevert), 0, GASLIMIT, dev::u256(1), ++hashTx, proxy));
    result = executeBC(txAmsterdam, *m_node.chainman);

    // Check create storage entry
    BOOST_CHECK_EQUAL(result.first[0].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[0].execRes.gasUsed, 65667);
    BOOST_CHECK_EQUAL(result.first[0].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[0].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[0].execRes.output.size(), 0);

    // Check create two storage entries
    BOOST_CHECK_EQUAL(result.first[1].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[1].execRes.gasUsed, 71149);
    BOOST_CHECK_EQUAL(result.first[1].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[1].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[1].execRes.output.size(), 0);

    // Check create and clear storage entry
    BOOST_CHECK_EQUAL(result.first[2].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[2].execRes.gasUsed, 29587);
    BOOST_CHECK_EQUAL(result.first[2].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[2].execRes.gasRefunded, 19200);
    BOOST_CHECK_EQUAL(result.first[2].execRes.output.size(), 0);

    // Check update storage entry
    BOOST_CHECK_EQUAL(result.first[3].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[3].execRes.gasUsed, 26624);
    BOOST_CHECK_EQUAL(result.first[3].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[3].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[3].execRes.output.size(), 0);

    // Check clear storage entry
    BOOST_CHECK_EQUAL(result.first[4].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[4].execRes.gasUsed, 21502);
    BOOST_CHECK_EQUAL(result.first[4].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[4].execRes.gasRefunded, 4800);
    BOOST_CHECK_EQUAL(result.first[4].execRes.output.size(), 0);

    // Check deploy contract
    BOOST_CHECK_EQUAL(result.first[5].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[5].execRes.gasUsed, 81098);
    BOOST_CHECK_EQUAL(result.first[5].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[5].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[5].execRes.output.size(), 0);

    // Check deploy contract create2
    BOOST_CHECK_EQUAL(result.first[6].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[6].execRes.gasUsed, 103352);
    BOOST_CHECK_EQUAL(result.first[6].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[6].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[6].execRes.output.size(), 0);

    // Check create and destroy contract
    BOOST_CHECK_EQUAL(result.first[7].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[7].execRes.gasUsed, 89134);
    BOOST_CHECK_EQUAL(result.first[7].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[7].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[7].execRes.output.size(), 0);

    // Check deploy contract and send
    BOOST_CHECK_EQUAL(result.first[8].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[8].execRes.gasUsed, 81495);
    BOOST_CHECK_EQUAL(result.first[8].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[8].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[8].execRes.output.size(), 0);

    // Check create storage entry and revert
    BOOST_CHECK_EQUAL(result.first[9].execRes.excepted, dev::eth::TransactionException::RevertInstruction);
    BOOST_CHECK_EQUAL(result.first[9].execRes.gasUsed, 48918);
    BOOST_CHECK_EQUAL(result.first[9].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[9].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[9].execRes.output.size(), 100);

    // Check create storage entry and catch revert
    BOOST_CHECK_EQUAL(result.first[10].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[10].execRes.gasUsed, 51964);
    BOOST_CHECK_EQUAL(result.first[10].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[10].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[10].execRes.output.size(), 0);

    // Check deploy contract and revert
    BOOST_CHECK_EQUAL(result.first[11].execRes.excepted, dev::eth::TransactionException::RevertInstruction);
    BOOST_CHECK_EQUAL(result.first[11].execRes.gasUsed, 81302);
    BOOST_CHECK_EQUAL(result.first[11].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[11].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[11].execRes.output.size(), 100);

    // Check create storage entry and nested revert
    BOOST_CHECK_EQUAL(result.first[12].execRes.excepted, dev::eth::TransactionException::None);
    BOOST_CHECK_EQUAL(result.first[12].execRes.gasUsed, 129417);
    BOOST_CHECK_EQUAL(result.first[12].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[12].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[12].execRes.output.size(), 0);

    // Check nested storage revert
    BOOST_CHECK_EQUAL(result.first[13].execRes.excepted, dev::eth::TransactionException::RevertInstruction);
    BOOST_CHECK_EQUAL(result.first[13].execRes.gasUsed, 126256);
    BOOST_CHECK_EQUAL(result.first[13].execRes.stateGasUsed, 0);
    BOOST_CHECK_EQUAL(result.first[13].execRes.gasRefunded, 0);
    BOOST_CHECK_EQUAL(result.first[13].execRes.output.size(), 100);
}

BOOST_AUTO_TEST_CASE(empty_test_after_fork){
    genesisLoading();
    createNewBlocks(this, 499);
    dev::h256 hashTx(HASHTX);
}

BOOST_AUTO_TEST_CASE(empty_test_before_fork){
    genesisLoading();
    createNewBlocks(this, 498);
    dev::h256 hashTx(HASHTX);
}

BOOST_AUTO_TEST_SUITE_END()

}
