#ifndef CYCLUS_TRICYCLE_FLEXIBLE_FUSION_PLANT_H_
#define CYCLUS_TRICYCLE_FLEXIBLE_FUSION_PLANT_H_

#include <string>

#include "cyclus.h"
#include "boost/shared_ptr.hpp"
#include "pyne.h"
#include <Eigen/Dense>
#include <unsupported/Eigen/MatrixFunctions>

using cyclus::Material;

namespace tricycle {

/// @class FlexibleFusionPlant
/// The FlexibleFusionPlant class inherits from the Facility class and is
/// dynamically loaded by the Agent class when requested.
///
/// @section intro Introduction
/// This agent is designed to function as a basic representation of a fusion
/// power plant with respect to tritium flows. This version only tracks 
/// tritium; not lithium or He. Allows an arbitrary number of components
/// where tritium may reside and migrate to and from - hence 'flexible'.
/// Also allows specifying a plant failure frequency, causing the plant
/// to randomly fail to operate, e.g., due to a plasma disruption.
///
/// @section agentparams Agent Parameters
/// fusion_power: the electrical power in MW produced by the plant.
/// TBR: tritium breeding ratio
/// components: the names of the components that make up the plant. Required
/// components are 'storage', and 'breeder'. There can be any number
/// of components.
///
/// @section optionalparams Optional Parameters
/// TBE: tritium burn efficiency, the fraction of tritium sent to the plasma
/// which is burned. Defaults to 1.
/// failure_frequency: the frequency (per year) with which the plant shuts
/// down - a measure of plant reliability. Defaults to 0, i.e., perfectly
/// reliable.
/// shutdown_duration: the number of timesteps following a failure for which
/// the plant is shutdown. Defaults to 1, i.e., shutdown for a single step.
/// transfer_from: list of components from which tritium is transferred/lost.
/// Must have the same size as transfer_to and transfer_rate, with each entry
/// corresponding to the same to-from-rate triplet.
/// transfer_to: list of components to which tritium is transferred/lost.
/// Must have the same size as transfer_from and transfer_rate, with each entry
/// corresponding to the same to-from-rate triplet.
/// transfer_rate: list of rates (1/s) at which tritium is transferred from
/// one component to another.
/// Must have the same size as transfer_to and transfer_from, with each entry
/// corresponding to the same to-from-rate triplet.
/// escape_fraction: list of fractions of the unburned tritium which escapes
/// to a given component.
/// Must have the same size as escape_to with each entry corresponding
/// to the same to-fraction doublet.
/// escape_to: list of components to which tritium escapes from the plasma.
/// Must have the same size as escape_fraction with each entry corresponding
/// to the same to-fraction doublet.
/// fuel_incommod: name of the incoming fuel, defaults to 'Tritium'.
/// fuel_outcommod: name of the outgoing fuel in excess of what is required.
/// Defaults to 'Tritium'.
/// reserve_inventory: mass of tritium (kg) which must be kept in reserve
/// for the plant to operate. Defaults to 0.
/// startup_inventory: mass of tritium (kg) required to first begin operation.
/// Defaults to 0.
/// refuel_mode: Method of refuelling the reactor. Can be either 'schedule'
/// or 'fill'. Defaults to 'fill'.
/// buy_quantity: Amount of tritium purchased in schedule fuelling mode.
/// Defaults of 0.1 kg per purchase.
/// buy_frequency: How frequently (in timesteps) the reactor attempts to 
/// purchase new fuel. Defaults to 1, i.e., purchasing every timestep.
/// compute_startup: recomputes the startup inventory based on the transition
/// rate matrix. Overwrites any input value.
///
/// @section detailed Detailed Behavior
/// The plant consists of several 'components' which can each contain tritium.
/// During Tick, the plant decides whether to operate based on several factors.
/// If the plant has not previously operated, it checks whether it has a
/// sufficiently large startup_inventory. If the plant has previously operated,
/// it instead checks whether it has a sufficient inventory currently in storage.
/// Finally, the plant may fail during a step, depending on its failure_frequency.
/// A failure probability is calculated, a random number is generated, and
/// its value then determines whether the plant operates. If it fails, it 
/// will not operate for a specified number of timesteps.
///
/// Whether or not the plant operates, the tritium in the system will be evolved.
/// Operation only determines whether tritium is extracted from storage and into
/// the plasma, and whether tritium is then bred in the blanket or escapes the
/// plasma and into other components. If the plant does not operate, tritium 
/// will still leak/transfer from other components as specified, e.g., from the
/// blanket into storage.
///
/// Following operation, tritium in excess of the reserve is offered to be sold.
///
class FlexibleFusionPlant : public cyclus::Facility  {
 public:
  /// Constructor for FlexibleFusionPlant Class
  /// @param ctx the cyclus context for access to simulation-wide parameters
  explicit FlexibleFusionPlant(cyclus::Context* ctx);

  /// The Prime Directive
  /// Generates code that handles all input file reading and restart operations
  /// (e.g., reading from the database, instantiating a new object, etc.).
  /// @warning The Prime Directive must have a space before it! (A fix will be
  /// in 2.0 ^TM)

  #pragma cyclus


#pragma cyclus note { \
"niche": "FlexibleFusionPlant", \
"doc": \
  "The FlexibleFusionPlant class inherits from the Facility class and is "\
  "dynamically loaded by the Agent class when requested. "\
  "\n\n" \
  "Introduction: "\
  "\n\n" \
  "This agent is designed to function as a basic representation of a fusion "\
  "power plant with respect to tritium flows. This version only tracks "\
  "tritium; not lithium or He. Allows an arbitrary number of components "\
  "where tritium may reside and migrate to and from - hence 'flexible'. "\
  "Also allows specifying a plant failure frequency, causing the plant "\
  "to randomly fail to operate, e.g., due to a plasma disruption. "\
  "\n\n" \
  "Detailed Behavior: "\
  "\n\n" \
  "The plant consists of several 'components' which can each contain tritium. "\
  "During Tick, the plant decides whether to operate based on several factors. "\
  "If the plant has not previously operated, it checks whether it has a "\
  "sufficiently large startup_inventory. If the plant has previously operated, "\
  "it instead checks whether it has a sufficient inventory currently in storage. "\
  "Finally, the plant may fail during a step, depending on its failure_frequency. "\
  "A failure probability is calculated, a random number is generated, and "\
  "its value then determines whether the plant operates. If it fails, it "\
  "will not operate for a specified number of timesteps. "\
  "\n\n" \
  "Whether or not the plant operates, the tritium in the system will be evolved. "\
  "Operation only determines whether tritium is extracted from storage and into "\
  "the plasma, and whether tritium is then bred in the blanket or escapes the "\
  "plasma and into other components. If the plant does not operate, tritium "\
  "will still leak/transfer from other components as specified, e.g., from the "\
  "blanket into storage. "\
  "\n\n" \
  "Following operation, tritium in excess of the reserve is offered to be sold. "\
}

  /// Set up policies and buffers:
  virtual void EnterNotify();

  virtual ~FlexibleFusionPlant() {};

  /// The handleTick function specific to the FlexibleFusionPlant.
  /// @param time the time of the tick
  virtual void Tick();

  /// The handleTick function specific to the FlexibleFusionPlant.
  /// @param time the time of the tock
  virtual void Tock();

  /// A verbose printer for the FlexibleFusionPlant
  virtual std::string str();


 private:
  
  // Private methods
  bool ReadyToOperate();
  void OperateReactor(bool burn_tritium = true);
  void EstimateStartup();
  Eigen::MatrixXd BuildMatrix(double tritium_consumption_rate);
  double SequesteredTritium();
  void RecordInventories(double tritium_storage, double tritium_excess, 
                         double sequestered_tritium);
  // Helper for producing the tritium vector
  Eigen::VectorXd CurrentTritiumVector();

  //State Variables:
  #pragma cyclus var { \
    "doc": "Nameplate fusion power of the reactor", \
    "tooltip": "Nameplate fusion power", \
    "units": "MW", \
    "uitype": "range", \
    "range": [0, 1e299], \
    "uilabel": "Fusion Power" \
  }
  double fusion_power;
  
  #pragma cyclus var { \
    "doc": "Achievable system tritium breeding ratio before decay", \
    "tooltip": "Achievable system tritium breeding ratio before decay", \
    "units": "non-dimensional", \
    "uitype": "range", \
    "range": [0, 1e299], \
    "uilabel": "Tritium Breeding Ratio" \
  }
  double TBR;
  
  #pragma cyclus var { \
    "doc": "Tritium burn efficiency; fraction of tritium entering plasma which is burned", \
    "default": 1, \
    "tooltip": "Fraction of tritium entering the plasma which is burned", \
    "units": "non-dimensional", \
    "uitype": "range", \
    "range": [0, 1], \
    "uilabel": "Tritium Burn Efficiency" \
  }
  double TBE;

  #pragma cyclus var { \
    "doc": "Frequency of plant failures, causing an outage. Defines a Bernoulli "\
	   "distribution which decides whether the plant trips during a step.   "\
           "If there is a trip, the plant will be offline for at least 1 step.  ", \
    "default": 0, \
    "tooltip": "Plant failure frequency", \
    "units": "1/year", \
    "uitype": "range", \
    "range": [0, 1e299], \
    "uilabel": "Failure frequency" \
  }
  double failure_frequency;
  
  #pragma cyclus var { \
    "doc": "Number of steps during which the plant is shutdown following a failure.",\
    "default": 1, \
    "tooltip": "Post-failure shutdown duration", \
    "uitype": "range", \
    "range": [1, 1e299], \
    "uilabel": "Shutdown duration" \
  }
  int shutdown_duration;

  #pragma cyclus var {"tooltip":"Component names"}
  std::vector<std::string> components;

  #pragma cyclus var {"tooltip":"Transfer source components",\
                      "default": []}
  std::vector<std::string> transfer_from;

  #pragma cyclus var {"tooltip":"Transfer destination components",\
                      "default": []}
  std::vector<std::string> transfer_to;

  #pragma cyclus var {"tooltip":"Transfer rates",\
                      "units": "s^-1",\
                      "default": [],\
                      "range": [0, 1e299]}
  std::vector<double> transfer_rate;
  
  #pragma cyclus var {\
    "doc": "Fraction of unburned tritium which escapes to a given component. These "\
	   "should sum to 1, otherwise tritium will be lost without being recorded.",\
    "tooltip":"Fractions of unburned tritium",\
    "units": "dimensionless",\
    "default": [],\
    "range": [0, 1]}
  std::vector<double> escape_fraction;
  
  #pragma cyclus var {\
    "doc": "Names of components to which tritium escapes from the plasma", \
    "default": [],\
    "tooltip": "Tritium from plasma destination components"}
  std::vector<std::string> escape_to;

  #pragma cyclus var { \
    "doc": "Minimum tritium inventory to hold in reserve in case of tritium recovery system failure", \
    "tooltip": "Minimum tritium inventory to hold in reserve", \
    "units": "kg", \
    "default": 0, \
    "uilabel": "Reserve Inventory" \
  }
  double reserve_inventory;  

  #pragma cyclus var { \
    "doc": "Minimum tritium inventory to start the reactor from fresh. Should be greater "\
	   "than or equal to reserve inventory", \
    "tooltip": "Minimum tritium inventory to start the reactor", \
    "units": "kg", \
    "default": 0, \
    "uilabel": "Startup Inventory" \
  }
  double startup_inventory;  

  #pragma cyclus var { \
    "doc": "Determines whether to compute startup inventory based on the "\
	   "transition matrix.",\
    "tooltip": "Recomputes startup inventory", \
    "default": False, \
    "uilabel": "compute startup inventory" \
  }
  bool compute_startup;  

  #pragma cyclus var { \
    "doc": "Fresh fuel commodity", \
    "tooltip": "Name of fuel commodity requested", \
    "default": "Tritium", \
    "uilabel": "Fuel input commodity" \
  }
  std::string fuel_incommod;

  #pragma cyclus var { \
    "doc": "Output fuel commodity", \
    "tooltip": "Name of fuel commodity sold", \
    "default": "Tritium", \
    "uilabel": "Fuel output commodity" \
  }
  std::string fuel_outcommod;

  #pragma cyclus var { \
    "default": 'fill', \
    "doc": "Method of refueling the reactor", \
    "tooltip": "Options: 'schedule' or 'fill'", \
    "uitype": "combobox", \
    "categorical": ['schedule', 'fill'], \
    "uilabel": "Refuel Mode" \
  }
  std::string refuel_mode;

  #pragma cyclus var { \
    "default": 0.1, \
    "doc": "Quantity of fuel reactor tries to purchase in schedule mode", \
    "tooltip": "Defaults to 100g/purchase", \
    "units": "kg", \
    "uitype": "range", \
    "range": [0, 1e299], \
    "uilabel": "Buy quantity" \
  }
  double buy_quantity;

  #pragma cyclus var { \
    "default": 1, \
    "doc": "Frequency which reactor tries to purchase new fuel", \
    "tooltip": "Reactor is active for 1 timestep, then dormant for buy_frequency-1 timesteps", \
    "units": "Timesteps", \
    "uitype": "range", \
    "range": [0, 1e299], \
    "uilabel": "Buy frequency" \
  }
  int buy_frequency;

  //Resource Buffers and Trackers:
  // tritium_storage is a pointer to an element of tritium_buffers
  // tritium_buffers is the resource buffer for tritium in all plant components
  // tritium_excess is the tritium which can be supplied to other facilities
  cyclus::toolkit::ResBuf<cyclus::Material>* tritium_storage = nullptr;
  std::vector<cyclus::toolkit::ResBuf<cyclus::Material>> tritium_buffers;
  cyclus::toolkit::ResBuf<cyclus::Material> tritium_excess;

  cyclus::toolkit::MatlBuyPolicy fuel_startup_policy;
  cyclus::toolkit::MatlBuyPolicy fuel_refill_policy;

  cyclus::toolkit::MatlSellPolicy tritium_sell_policy;

  cyclus::toolkit::TotalInvTracker fuel_tracker;

  double burn_rate;
  double feed_rate;

  // Variables controlling failure frequency and recovery
  int recovery_counter = 0;
  double failure_probability;
  bool has_failed = false;

  // Controls whether to check for startup inventory
  // or reserve inventory in deciding to operate
  bool has_started = false;

  // Controls whether the plant can start selling tritium
  bool time_to_sell = false;

  //Materials:
  cyclus::Material::Ptr sequestered_tritium;

  // Transition rate matrices
  // One for with plasma, one for without
  Eigen::MatrixXd A_burn;
  Eigen::MatrixXd A_off;
  // And their exponentiated counterparts
  Eigen::MatrixXd EXPA_burn;
  Eigen::MatrixXd EXPA_off;

  // Indices of different components
  std::map<std::string,int> comp_index;
  
  // Buffer for dynamically-generated per-component column names passed to
  // AddVal. Must persist beyond the call to RecordInventories because Datum
  // stores a raw const char* rather than copying the string (see AddValBase).
  std::vector<std::string> column_names_buffer;
  
  // Private function for input checking
  void ValidateInput();

  // To keep tritium streams pure, it is sometimes necessary to modify the
  // decayed tritium materials to pull out the helium-3 that accumulates. 
  // This function does so by separating the two, such that the mass of the
  // decayed tritium is correct (as opposed to simply transmuting it back to T).
  void ExtractHelium(cyclus::toolkit::ResBuf<Material>& buf);

  // Private function for string checking
  void _require_string(std::map<std::string, int> string_map, 
		  std::string required, std::string error_string);

  // And away we go!
};

}  // namespace tricycle

#endif  // CYCLUS_TRICYCLE_FLEXIBLE_FUSION_PLANT_H_

